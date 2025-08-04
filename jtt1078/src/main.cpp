// project
#include "config.h"
#include "version.h"
#include "generated/jtt1078.emb.h"

// c++
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

// vcpkg registry
#include <fmt/format.h>
#include <fmt/ranges.h>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

// platform: Windows specific headers for console encoding
#ifdef _WIN32
#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN
#endif // !VC_EXTRALEAN
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif // !WIN32_LEAN_AND_MEAN
#include <Windows.h>
#endif


int main(int argc, char **argv)
{
	// Windows specific calls for console encoding
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
#endif

	auto console_logger = spdlog::stdout_color_mt("console");
	console_logger->set_pattern("%^[%Y-%m-%d %H:%M:%S.%e] [%s %#] [%l]%$ %v");
	spdlog::set_default_logger(console_logger);

	if (argc < 2) {
		SPDLOG_ERROR("Usage: {} <path-to-packet-file>", argv[0]);
		return -1;
	}

	// 1. Read the file in binary mode
	auto packet_path = argv[1];
	std::ifstream packet_file(packet_path, std::ios::binary);
	if (!packet_file.is_open()) {
		SPDLOG_ERROR("Failed to open file: {}", argv[1]);
		return -2;
	}

	// 2. Write the file in binary mode
	std::map<std::string, std::ofstream> video_files;

	// --- New Block-Reading Logic ---
	int packet_count = 0;
	const size_t HEADER_STATIC_SIZE = 16;
	const size_t HEADER_PASS_THROUGH_FRAME_SIZE = 18;
	const size_t HEADER_AUDIO_FRAME_SIZE = 26;
	const size_t HEADER_VIDEO_FRAME_SIZE = 30;
	const std::vector<uint8_t> magic_number = { 0x30, 0x31, 0x63, 0x64 };

	// Loop as long as there is data left to read
	std::vector<uint8_t> payload;
	while (packet_file.peek() != EOF) {
		long long packet_start_offset = packet_file.tellg();

		// STEP 1: Read the fixed-size header
		std::vector<uint8_t> header(HEADER_STATIC_SIZE);
		packet_file.read(reinterpret_cast<char *>(header.data()), HEADER_STATIC_SIZE);

		// Check if we read a full header, otherwise we're at the end
		if (static_cast<size_t>(packet_file.gcount()) < HEADER_STATIC_SIZE) {
			if (packet_file.gcount() > 0) {
				SPDLOG_WARN("Incomplete header at end of file. Read {} bytes, expected {}.", packet_file.gcount(), HEADER_STATIC_SIZE);
			}
			break; // Exit loop
		}

		// STEP 2: Validate the header by checking the magic number
		while (!std::equal(magic_number.begin(), magic_number.end(), header.begin())) {
			packet_start_offset = packet_file.tellg();
			SPDLOG_ERROR("Invalid magic number at offset 0x{:x}. Re-sync header.", packet_start_offset);

			// skip invalid data

			// test first HEADER_STATIC_SIZE - magic_number.size() elements
			while (header.size() > magic_number.size()) {
				std::vector<uint8_t> t;
				t.insert(t.end(), header.begin() + 1, header.end());
				header = t;

				if (std::equal(magic_number.begin(), magic_number.end(), header.begin())) {
					auto free_size = HEADER_STATIC_SIZE - header.size();
					if (free_size > 0) {
						// resize
						header.resize(HEADER_STATIC_SIZE);
						// fill free space
						packet_file.read(reinterpret_cast<char *>(header.data() + HEADER_STATIC_SIZE - free_size), free_size);
						// Check if we read a full header, otherwise we're at the end
						if (static_cast<size_t>(packet_file.gcount()) < free_size) {
							if (packet_file.gcount() > 0) {
								SPDLOG_WARN("Re-sync header. Read {} bytes, expected {}.", packet_file.gcount(), free_size);
							}
							return -3; // Exit loop
						}
					}
					break;
				}
			}

			// read HEADER_STATIC_SIZE + 1 - magic_number.size() elements
			if (!std::equal(magic_number.begin(), magic_number.end(), header.begin())) {
				// remove first element
				std::vector<uint8_t> t;
				t.insert(t.end(), header.begin() + 1, header.end());
				header = t;
				header.resize(HEADER_STATIC_SIZE);

				// fill free space
				packet_file.read(reinterpret_cast<char *>(header.data() + magic_number.size() - 1), HEADER_STATIC_SIZE + 1 - magic_number.size());

				// Check if we read a full header, otherwise we're at the end
				if (static_cast<size_t>(packet_file.gcount()) < HEADER_STATIC_SIZE + 1 - magic_number.size()) {
					if (packet_file.gcount() > 0) {
						SPDLOG_WARN("Re-sync header. Read {} bytes, expected {}.", packet_file.gcount(), HEADER_STATIC_SIZE + 1 - magic_number.size());
					}
					break; // Exit loop
				}
			}
		}

		// STEP 3: Read optional data
		size_t total_header_size = 0;
		size_t body_length_begin_pos = 0;
		size_t body_length_end_pos = 0;
		bool is_video_frame = false;
		auto view = emboss_jtt::MakeJt1078RtpPacketView(&header);
		if (view.frame_type().Read() == emboss_jtt::FrameType::PASS_THROUTH) {
			total_header_size = HEADER_PASS_THROUGH_FRAME_SIZE;  // pass through
			body_length_begin_pos = 16;
			body_length_end_pos = 17;
		}
		else if (view.frame_type().Read() == emboss_jtt::FrameType::AUDIO_SAMPLE) {
			total_header_size = HEADER_AUDIO_FRAME_SIZE;  // audio
			body_length_begin_pos = 24;
			body_length_end_pos = 25;
		}
		else {
			total_header_size = HEADER_VIDEO_FRAME_SIZE;  // video
			body_length_begin_pos = 28;
			body_length_end_pos = 29;
			is_video_frame = true;
		}
		size_t to_be_read_size = total_header_size - HEADER_STATIC_SIZE;
		std::vector<uint8_t> to_be_read_buf(to_be_read_size);
		packet_file.read(reinterpret_cast<char *>(to_be_read_buf.data()), to_be_read_buf.size());
		if (static_cast<size_t>(packet_file.gcount()) < to_be_read_size) {
			if (packet_file.gcount() > 0) {
				SPDLOG_WARN("Incomplete header at end of file. Read {} bytes, expected {}.", packet_file.gcount(), to_be_read_size);
			}
			break; // Exit loop
		}
		header.insert(header.end(), to_be_read_buf.begin(), to_be_read_buf.end());
		view = emboss_jtt::MakeJt1078RtpPacketView(&header);
		SPDLOG_LOGGER_CALL(spdlog::default_logger(), is_video_frame ? spdlog::level::info : spdlog::level::warn, "packet: 0x{:x}, pos: 0x{:x}, data: Jt1078RtpPacket {}\n",
			packet_count, packet_start_offset, emboss::WriteToString(view, emboss::TextOutputOptions().Multiline(true).WithNumericBase(16).WithIndent("  ").WithAllowPartialOutput(true).WithComments(true)));

		// STEP 4: Extract payload length from the last two bytes of the header (Big Endian)
		uint16_t payload_length = view.body_length().Read();

		// STEP 5: Read the payload based on the extracted length
		payload.resize(payload_length);
		if (payload_length > 0) {
			packet_file.read(reinterpret_cast<char *>(payload.data()), payload_length);
			if (static_cast<size_t>(packet_file.gcount()) < payload_length) {
				SPDLOG_ERROR("Incomplete payload for packet at offset {}. Expected {}, read {}. Halting.",
					packet_start_offset, payload_length, packet_file.gcount());
				break;
			}

			// STEP65: Write video frame to file
			if (is_video_frame) {
				auto video_path = fmt::format("{}.{}", argv[1], fmt::format("{:02x}", fmt::join(view.phone_number().BackingStorage(), "")));
				auto iter = video_files.find(video_path);
				if (iter == video_files.end()) {
					std::ofstream video_file(video_path, std::ios::binary | std::ios::out | std::ios::trunc);
					if (!video_file.is_open()) {
						SPDLOG_ERROR("Failed to open file: {}", video_path);
						return -2;
					}
					video_files.emplace(video_path, std::move(video_file));
					iter = video_files.find(video_path);
				}

				iter->second.write(reinterpret_cast<char *>(payload.data()), payload_length);
			}
		}

		packet_count++;

		//std::string s;
		//std::cin >> s;
	}

	SPDLOG_INFO("Finished processing file. Total valid packets found: {}", packet_count);

	packet_file.close();

	for (auto iter = video_files.begin(); iter != video_files.end(); iter++) {
		iter->second.close();
	}
	video_files.clear();

	return 0;
}