import os
import subprocess

if __name__ == "__main__":
    if os.name == "nt":
        py3 = "python.exe"
    else:
        py3 = "python3"

    subprocess.run([py3, "embossc.py",  "--generate", "cc", "--output-path",
                   "generated", "--output-file", "jtt1078.emb.h", "proto/jtt1078.emb"])
