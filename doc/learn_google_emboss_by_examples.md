# Emboss `.emb` File Analysis and Summary

This document summarizes the analysis of `.emb` files found in the `testdata` directory of the Emboss project, followed by a comprehensive overview of Emboss language features.

## `.emb` File Analysis

### 1. `testdata/absolute_cpp_namespace.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# This file tests the @cpp_namespace attribute with an absolute namespace.

@cpp_namespace("::foo::bar")
structure AbsoluteNamespaceTest:
  0x00: 0x04  uint32  value
```
**文件分析：**

1.  **目的**: 如文件注释所示，此文件旨在测试 `@cpp_namespace` 属性与绝对命名空间的使用。
2.  **`@cpp_namespace("::foo::bar")` 属性**: 这是此文件的核心。它是一个 Emboss 属性，用于指定在生成 C++ 代码时，`AbsoluteNamespaceTest` 结构体应该被放置在哪个 C++ 命名空间中。
    *   `::foo::bar` 表示一个**绝对命名空间**。开头的 `::` 表示从全局命名空间开始。这意味着无论此 Emboss 文件在模块结构中的位置如何，生成的 C++ 代码都会直接位于 `foo::bar` 命名空间内，而不是嵌套在其他任何父命名空间中。
3.  **`structure AbsoluteNamespaceTest:`**: 定义了一个名为 `AbsoluteNamespaceTest` 的结构体。
4.  **`0x00: 0x04 uint32 value`**: 在 `AbsoluteNamespaceTest` 结构体内部，定义了一个字段：
    *   `0x00`: 字段的起始偏移量（从结构体开始）。
    *   `0x04`: 字段的大小（4 字节）。
    *   `uint32`: 字段的数据类型，表示一个无符号 32 位整数。
    *   `value`: 字段的名称。

简而言之，这个文件展示了如何使用 `@cpp_namespace` 属性将一个 Emboss 结构体映射到一个特定的、绝对的 C++ 命名空间中。

### 2. `testdata/alignments.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Structures which can be used be test code to check that alignment
-- information is properly propagated through Emboss views.

[$default byte_order: "BigEndian"]
[(cpp) namespace: "emboss::test"]


struct Alignments:
  0  [+4]   Placeholder4     zero_offset
  0  [+6]   Placeholder6     zero_offset_substructure
  2  [+6]   Placeholder6     two_offset_substructure
  3  [+4]   Placeholder4     three_offset
  4  [+4]   Placeholder4     four_offset
  11 [+4]   Placeholder4     eleven_offset
  12 [+4]   Placeholder4     twelve_offset
  0  [+12]  Placeholder4[3]  zero_offset_four_stride_array
  0  [+24]  Placeholder6[4]  zero_offset_six_stride_array
  3  [+12]  Placeholder4[3]  three_offset_four_stride_array
  4  [+24]  Placeholder6[4]  four_offset_six_stride_array


struct Placeholder4:
  -- Four-byte structure used as a byte-oriented placeholder so that type
  -- alignment can be tested without any of the bit/byte interface types.
  0 [+4]  UInt  dummy


struct Placeholder6:
  -- Six-byte structure.  Includes Placeholder4 so that substructure alignments
  -- can be checked.
  0 [+4]  Placeholder4  zero_offset
  2 [+4]  Placeholder4  two_offset
```
**文件分析：**

1.  **目的**: 如文件注释所示，此文件定义了一些结构体，用于测试 Emboss 视图中对齐信息是否正确传播。这对于确保生成的代码能够正确地处理内存布局和数据访问至关重要。

2.  **全局属性**:
    *   `[$default byte_order: "BigEndian"]`: 设置默认的字节序为大端序（Big Endian）。这意味着在没有明确指定字节序的字段中，多字节数据将以最高有效字节在前的方式存储。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Alignments`**: 这个结构体是测试对齐的核心。它包含了各种偏移量和大小的字段，以及数组，以模拟不同的对齐场景。
    *   `0 [+4] Placeholder4 zero_offset`: 在偏移量 0 处有一个 `Placeholder4` 类型的字段，大小为 4 字节。
    *   `0 [+6] Placeholder6 zero_offset_substructure`: 在偏移量 0 处有一个 `Placeholder6` 类型的字段，大小为 6 字节。注意，它与 `zero_offset` 字段共享起始偏移量，这在某些情况下可能用于测试重叠字段或联合体。
    *   `2 [+6] Placeholder6 two_offset_substructure`: 在偏移量 2 处有一个 `Placeholder6` 类型的字段，大小为 6 字节。
    *   `3 [+4] Placeholder4 three_offset`: 在偏移量 3 处有一个 `Placeholder4` 类型的字段，大小为 4 字节。
    *   `4 [+4] Placeholder4 four_offset`: 在偏移量 4 处有一个 `Placeholder4` 类型的字段，大小为 4 字节。
    *   `11 [+4] Placeholder4 eleven_offset`: 在偏移量 11 处有一个 `Placeholder4` 类型的字段，大小为 4 字节。
    *   `12 [+4] Placeholder4 twelve_offset`: 在偏移量 12 处有一个 `Placeholder4` 类型的字段，大小为 4 字节。
    *   `0 [+12] Placeholder4[3] zero_offset_four_stride_array`: 在偏移量 0 处有一个 `Placeholder4` 类型的数组，包含 3 个元素。总大小为 12 字节（3 * 4 字节）。
    *   `0 [+24] Placeholder6[4] zero_offset_six_stride_array`: 在偏移量 0 处有一个 `Placeholder6` 类型的数组，包含 4 个元素。总大小为 24 字节（4 * 6 字节）。
    *   `3 [+12] Placeholder4[3] three_offset_four_stride_array`: 在偏移量 3 处有一个 `Placeholder4` 类型的数组，包含 3 个元素。总大小为 12 字节。
    *   `4 [+24] Placeholder6[4] four_offset_six_stride_array`: 在偏移量 4 处有一个 `Placeholder6` 类型的数组，包含 4 个元素。总大小为 24 字节。

4.  **`struct Placeholder4`**:
    *   这是一个 4 字节的占位符结构体，内部只有一个 `UInt` 类型的 `dummy` 字段，大小为 4 字节。它的作用是提供一个固定大小的类型，以便在 `Alignments` 结构体中进行对齐测试。

5.  **`struct Placeholder6`**:
    *   这是一个 6 字节的占位符结构体。它内部包含两个 `Placeholder4` 类型的字段，分别在偏移量 0 和 2 处。这允许测试子结构体的对齐情况。

**总结：**

`alignments.emb` 文件通过定义具有不同偏移量、大小和数组的结构体，旨在全面测试 Emboss 编译器在生成代码时如何处理内存对齐。这对于确保生成的 C++ 代码能够正确地访问和解释底层二进制数据至关重要，尤其是在处理硬件寄存器或网络协议等需要精确内存布局的场景。

### 3. `testdata/anonymous_bits.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct Foo:
  0  [+4]  bits:
    31 [+1]       Flag  high_bit
    14 [+4]       enum  bar:
      BAR = 0
      BAZ = 1

    0  [+1]       Flag  first_bit

  4  [+4]  bits:
    # The last byte is intentionally unused, in order to test that Ok() checks
    # the readability of all the bits, not just the ones that have names.
    23 [+1]       Flag  bit_23
    0  [+1]       Flag  low_bit
```
**文件分析：**

1.  **目的**: 此文件主要测试 Emboss 中**匿名位域（anonymous bits）**的定义和使用。匿名位域允许在结构体中定义一个位域，但不需要为其指定一个名称，从而可以直接访问其内部的位字段。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序（Little Endian）。这意味着在没有明确指定字节序的字段中，多字节数据将以最低有效字节在前的方式存储。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Foo`**: 定义了一个名为 `Foo` 的结构体。

4.  **第一个匿名位域 (`0 [+4] bits:`)**:
    *   在结构体 `Foo` 的偏移量 0 处，定义了一个大小为 4 字节（32 位）的匿名位域。
    *   **`31 [+1] Flag high_bit`**: 在这个 32 位位域中，定义了一个名为 `high_bit` 的 `Flag` 类型字段。它从位 31 开始，占用 1 位。`Flag` 类型通常表示一个布尔值（0 或 1）。
    *   **`14 [+4] enum bar:`**: 在位 14 处，定义了一个大小为 4 位（注意这里是位，不是字节）的匿名枚举类型 `bar`。
        *   `BAR = 0`
        *   `BAZ = 1`
        这个枚举没有名称，但其内部的枚举值可以直接通过 `Foo.bar.BAR` 或 `Foo.bar.BAZ` 访问（在生成的代码中）。
    *   **`0 [+1] Flag first_bit`**: 在位 0 处，定义了一个名为 `first_bit` 的 `Flag` 类型字段，占用 1 位。

5.  **第二个匿名位域 (`4 [+4] bits:`)**:
    *   在结构体 `Foo` 的偏移量 4 处，定义了另一个大小为 4 字节（32 位）的匿名位域。
    *   **`23 [+1] Flag bit_23`**: 在位 23 处，定义了一个名为 `bit_23` 的 `Flag` 类型字段，占用 1 位。
    *   **`0 [+1] Flag low_bit`**: 在位 0 处，定义了一个名为 `low_bit` 的 `Flag` 类型字段，占用 1 位。
    *   **注释**: `# The last byte is intentionally unused, in order to test that Ok() checks # the readability of all the bits, not just the ones that have names.` 这条注释非常重要。它表明这个匿名位域的最后一个字节是故意留空的，目的是测试 Emboss 生成的 `Ok()` 方法（通常用于检查视图是否有效或可读）是否会检查所有位，而不仅仅是那些有名称的位。这有助于确保即使是未使用的位，其可读性也会被正确验证。

**总结：**

`anonymous_bits.emb` 文件展示了 Emboss 如何处理匿名位域，以及如何在这些位域中定义不同类型的字段（如 `Flag` 和 `enum`）。它还强调了 Emboss 在生成代码时对位域完整性检查的关注，即使是未命名的或未使用的位也会被考虑在内。

### 4. `testdata/auto_array_size.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct Element:
  0 [+1]  UInt  a
  1 [+1]  UInt  b


struct AutoSize:
  0    [+1]    UInt       array_size (a)
  1    [+4]    UInt:8[]   four_byte_array
  5    [+8]    Element[]  four_struct_array
  13   [+a]    UInt:8[]   dynamic_byte_array
  13+a [+2*a]  Element[]  dynamic_struct_array
```
**文件分析：**

1.  **目的**: 此文件主要测试 Emboss 中**自动数组大小（auto array size）**的特性。这意味着数组的大小可以由其他字段的值或表达式来决定，而不是固定为编译时常量。这对于处理可变长度的数据结构非常有用。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Element`**:
    *   定义了一个简单的结构体 `Element`，包含两个 1 字节的无符号整数 `a` 和 `b`。这个结构体将被用作 `AutoSize` 结构体中数组的元素类型。

4.  **`struct AutoSize`**: 定义了一个名为 `AutoSize` 的结构体，展示了不同类型的自动数组大小定义。

    *   **`0 [+1] UInt array_size (a)`**:
        *   这是一个 1 字节的无符号整数字段，名为 `array_size`。
        *   `(a)` 表示这个字段的值将作为后续字段 `dynamic_byte_array` 和 `dynamic_struct_array` 的大小参数 `a`。这是 Emboss 中定义动态大小数组的关键机制。

    *   **`1 [+4] UInt:8[] four_byte_array`**:
        *   这是一个从偏移量 1 开始，大小为 4 字节的数组。
        *   `UInt:8` 表示数组的每个元素是一个 8 位的无符号整数（即一个字节）。
        *   `[]` 表示这是一个数组，但没有显式指定元素数量。Emboss 会根据字段的总大小和元素类型的大小自动计算数组的元素数量。在这种情况下，4 字节 / 1 字节/元素 = 4 个元素。

    *   **`5 [+8] Element[] four_struct_array`**:
        *   这是一个从偏移量 5 开始，大小为 8 字节的数组。
        *   `Element` 是前面定义的结构体，其大小为 2 字节（`a` + `b`）。
        *   `[]` 同样表示自动计算元素数量。在这种情况下，8 字节 / 2 字节/元素 = 4 个元素。

    *   **`13 [+a] UInt:8[] dynamic_byte_array`**:
        *   这是一个从偏移量 13 开始的数组。
        *   `[+a]` 表示这个数组的总大小由前面定义的 `array_size` 字段的值 `a` 来决定。
        *   `UInt:8[]` 表示数组元素是 8 位无符号整数。
        *   这意味着 `dynamic_byte_array` 的长度将是 `array_size` 字段的值。

    *   **`13+a [+2*a] Element[] dynamic_struct_array`**:
        *   这是一个从偏移量 `13+a` 开始的数组。这表明它的起始偏移量依赖于 `dynamic_byte_array` 的大小。
        *   `[+2*a]` 表示这个数组的总大小是 `array_size` 字段的值 `a` 的两倍。
        *   `Element[]` 表示数组元素是 `Element` 结构体。由于 `Element` 结构体的大小是 2 字节，所以 `2*a` 字节的总大小意味着数组将包含 `a` 个 `Element` 结构体。

**总结：**

`auto_array_size.emb` 文件是 Emboss 中处理可变长度数据结构的一个很好的例子。它展示了如何：
*   使用 `(field_name)` 语法将一个字段的值作为后续数组大小的参数。
*   通过指定数组的总大小，让 Emboss 自动计算数组的元素数量。
*   定义动态大小的数组，其大小由其他字段的值决定。
*   定义依赖于前面动态大小字段的偏移量的字段。

这种能力在处理网络协议、文件格式等场景中非常有用，因为这些场景通常包含长度字段，用于指示后续数据的长度。

### 5. `testdata/bcd.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Tests for various sizes of Binary-Coded Decimal (BCD) integers.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct BcdSizes:
  0  [+1]         Bcd  one_byte
  1  [+2]         Bcd  two_byte
  3  [+3]         Bcd  three_byte
  6  [+4]         Bcd  four_byte
  10 [+5]         Bcd  five_byte
  15 [+6]         Bcd  six_byte
  21 [+7]         Bcd  seven_byte
  28 [+8]         Bcd  eight_byte
  36 [+4]  bits:
    0  [+4]       Bcd  four_bit
    4  [+6]       Bcd  six_bit
    10 [+10]      Bcd  ten_bit
    20 [+12]      Bcd  twelve_bit


struct BcdBigEndian:
  [$default byte_order: "BigEndian"]
  0 [+4]  Bcd  four_byte
```
**文件分析：**

1.  **目的**: 此文件主要测试 Emboss 对**二进制编码的十进制（Binary-Coded Decimal, BCD）**整数的支持，包括不同字节和位大小的 BCD 字段。BCD 编码通常用于需要精确表示十进制数字的场景，例如金融计算或某些硬件接口。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct BcdSizes`**: 定义了一个名为 `BcdSizes` 的结构体，用于测试不同字节大小的 BCD 字段。

    *   `0 [+1] Bcd one_byte`: 一个 1 字节的 BCD 字段。
    *   `1 [+2] Bcd two_byte`: 一个 2 字节的 BCD 字段。
    *   `3 [+3] Bcd three_byte`: 一个 3 字节的 BCD 字段。
    *   `6 [+4] Bcd four_byte`: 一个 4 字节的 BCD 字段。
    *   `10 [+5] Bcd five_byte`: 一个 5 字节的 BCD 字段。
    *   `15 [+6] Bcd six_byte`: 一个 6 字节的 BCD 字段。
    *   `21 [+7] Bcd seven_byte`: 一个 7 字节的 BCD 字段。
    *   `28 [+8] Bcd eight_byte`: 一个 8 字节的 BCD 字段。

    *   `36 [+4] bits:`: 在偏移量 36 处，定义了一个 4 字节（32 位）的匿名位域，用于测试不同位大小的 BCD 字段。
        *   `0 [+4] Bcd four_bit`: 一个 4 位的 BCD 字段。
        *   `4 [+6] Bcd six_bit`: 一个 6 位的 BCD 字段。
        *   `10 [+10] Bcd ten_bit`: 一个 10 位的 BCD 字段。
        *   `20 [+12] Bcd twelve_bit`: 一个 12 位的 BCD 字段。

4.  **`struct BcdBigEndian`**: 定义了一个名为 `BcdBigEndian` 的结构体，用于测试在大端序下 BCD 字段的行为。

    *   `[$default byte_order: "BigEndian"]`: 在这个结构体内部，将默认字节序覆盖为大端序。这表明 Emboss 允许在结构体级别覆盖全局的字节序设置。
    *   `0 [+4] Bcd four_byte`: 一个 4 字节的 BCD 字段，它将使用大端序进行编码和解码。

**总结：**

`bcd.emb` 文件全面测试了 Emboss 对 BCD 整数的支持，包括不同字节和位大小的 BCD 字段，以及在不同字节序下的行为。这对于处理那些依赖 BCD 编码的特定数据格式（例如，某些通信协议或旧系统的数据存储）非常重要。

### 6. `testdata/bits.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test `.emb` for the `bits` construct.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


bits OneByte:
  7 [+1]  Flag  high_bit
  6 [+1]  Flag  less_high_bit
  2 [+4]  UInt  mid_nibble
  1 [+1]  Flag  less_low_bit
  0 [+1]  Flag  low_bit


bits FourByte:
  bits TwoByteWithGaps:
    15 [+1]  Flag  high_bit
    6  [+4]  UInt  mid_nibble
    0  [+1]  Flag  low_bit

  28 [+4]   UInt             high_nibble
  20 [+8]   OneByte          one_byte
  4  [+16]  TwoByteWithGaps  two_byte
  0  [+4]   UInt             raw_low_nibble
    # Check that the [requires] attribute works on bits fields just like it does
    # on struct fields.
    [requires: 1 <= this <= 15]
  let low_nibble = raw_low_nibble + 100


bits ArrayInBits:
  15 [+1]   Flag    lone_flag
  0  [+12]  Flag[]  flags


struct ArrayInBitsInStruct:
  0 [+2]  ArrayInBits  array_in_bits


struct StructOfBits:
  0                   [+1]  OneByte                   one_byte
  1                   [+2]  FourByte.TwoByteWithGaps  two_byte
  3                   [+4]  FourByte                  four_byte
  one_byte.mid_nibble [+1]  UInt                      located_byte


struct BitArray:
  0 [+8]  OneByte[8]  one_byte
```
**文件分析：**

1.  **目的**: 此文件是专门用于测试 Emboss 中 `bits` 构造的各种功能和用法。`bits` 构造允许用户定义位域，即在字节内部以位为单位来定义字段。这对于处理位标志、位掩码或需要精确位级控制的数据非常有用。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`bits OneByte`**:
    *   定义了一个名为 `OneByte` 的位域，总大小为 1 字节（8 位）。
    *   它包含了多个 `Flag` 和 `UInt` 类型的字段，分布在不同的位偏移量和位长度上。
        *   `7 [+1] Flag high_bit`: 在位 7 处，1 位的 `Flag`。
        *   `6 [+1] Flag less_high_bit`: 在位 6 处，1 位的 `Flag`。
        *   `2 [+4] UInt mid_nibble`: 在位 2 处，4 位的 `UInt`。
        *   `1 [+1] Flag less_low_bit`: 在位 1 处，1 位的 `Flag`。
        *   `0 [+1] Flag low_bit`: 在位 0 处，1 位的 `Flag`。
    *   这展示了如何在单个字节内定义和访问独立的位或位组。

4.  **`bits FourByte`**:
    *   定义了一个名为 `FourByte` 的位域，总大小为 4 字节（32 位）。
    *   **嵌套位域 `bits TwoByteWithGaps`**:
        *   在 `FourByte` 内部，定义了一个嵌套的位域 `TwoByteWithGaps`。这表明 Emboss 支持位域的嵌套。
        *   `15 [+1] Flag high_bit`: 在位 15 处，1 位的 `Flag`。
        *   `6 [+4] UInt mid_nibble`: 在位 6 处，4 位的 `UInt`。
        *   `0 [+1] Flag low_bit`: 在位 0 处，1 位的 `Flag`。
    *   **其他字段**:
        *   `28 [+4] UInt high_nibble`: 在位 28 处，4 位的 `UInt`。
        *   `20 [+8] OneByte one_byte`: 在位 20 处，8 位的 `OneByte` 类型字段。这表明位域可以包含其他位域作为其字段。
        *   `4 [+16] TwoByteWithGaps two_byte`: 在位 4 处，16 位的 `TwoByteWithGaps` 类型字段。
        *   `0 [+4] UInt raw_low_nibble`: 在位 0 处，4 位的 `UInt`。
        *   **`[requires: 1 <= this <= 15]`**: 这是一个 `requires` 属性，用于对 `raw_low_nibble` 字段的值进行约束。它要求 `raw_low_nibble` 的值必须在 1 到 15 之间。这表明 `requires` 属性不仅适用于结构体字段，也适用于位域字段。
        *   **`let low_nibble = raw_low_nibble + 100`**: 这是一个 `let` 表达式，定义了一个名为 `low_nibble` 的计算字段。它的值是 `raw_low_nibble` 加上 100。这展示了位域中也可以使用计算字段。

5.  **`bits ArrayInBits`**:
    *   定义了一个名为 `ArrayInBits` 的位域。
    *   `15 [+1] Flag lone_flag`: 在位 15 处，1 位的 `Flag`。
    *   `0 [+12] Flag[] flags`: 在位 0 处，一个 12 位的 `Flag` 数组。这表明位域中也可以包含位数组。

6.  **`struct ArrayInBitsInStruct`**:
    *   定义了一个结构体 `ArrayInBitsInStruct`，其中包含一个 `ArrayInBits` 类型的字段 `array_in_bits`。这展示了如何在结构体中嵌入位域。

7.  **`struct StructOfBits`**:
    *   定义了一个结构体 `StructOfBits`，其中包含了不同类型的位域字段。
        *   `0 [+1] OneByte one_byte`: 1 字节的 `OneByte` 位域。
        *   `1 [+2] FourByte.TwoByteWithGaps two_byte`: 2 字节的 `FourByte` 位域中的 `TwoByteWithGaps` 嵌套位域。这展示了如何访问嵌套位域。
        *   `3 [+4] FourByte four_byte`: 4 字节的 `FourByte` 位域。
        *   `one_byte.mid_nibble [+1] UInt located_byte`: 这是一个位于 `one_byte` 位域的 `mid_nibble` 字段之后的 1 字节 `UInt` 字段。这展示了如何使用位域内部字段的偏移量来定义后续字段。

8.  **`struct BitArray`**:
    *   定义了一个结构体 `BitArray`。
    *   `0 [+8] OneByte[8] one_byte`: 8 字节的 `OneByte` 位域数组。这展示了如何定义位域的数组。

**总结：**

`bits.emb` 文件全面展示了 Emboss 中 `bits` 构造的强大功能和灵活性，包括：
*   在字节内部定义位字段。
*   嵌套位域。
*   位域中的 `requires` 属性和 `let` 表达式。
*   位域中的位数组。
*   在结构体中嵌入位域以及位域的数组。
*   使用位域内部字段的偏移量来定义后续字段。

这些特性使得 Emboss 能够非常精确地描述和操作二进制数据，这在低级编程、硬件接口和网络协议等领域非常有用。

### 7. `testdata/complex_offset.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test .emb with a struct with several consecutive packed fields.
--
-- This particular case stresses generated code; common subexpression
-- elimination is needed in the code generator or else the generated code is
-- very, *very* slow when compiled without optimizations.

[$default byte_order: "BigEndian"]
[(cpp) namespace: "emboss::test"]

struct Length:
  0 [+1]  UInt  length

struct Data:
  0 [+1]              Length    length
  1 [+length.length]  UInt:8[]  data

struct PackedFields:
  0  [+1]            Length    length1 (l1)
  0  [+l1.length+1]  Data      data1 (d1)
  let o1 = d1.$size_in_bytes
  o1 [+1]            Length    length2 (l2)
  o1 [+l2.length+1]  Data      data2 (d2)
  let o2 = o1 + d2.$size_in_bytes
  o2 [+1]            Length    length3 (l3)
  o2 [+l3.length+1]  Data      data3 (d3)
  let o3 = o2 + d3.$size_in_bytes
  o3 [+1]            Length    length4 (l4)
  o3 [+l4.length+1]  Data      data4 (d4)
  let o4 = o3 + d4.$size_in_bytes
  o4 [+1]            Length    length5 (l5)
  o4 [+l5.length+1]  Data      data5 (d5)
  let o5 = o4 + d5.$size_in_bytes
  o5 [+1]            Length    length6 (l6)
  o5 [+l6.length+1]  Data      data6 (d6)
```
**文件分析：**

1.  **目的**: 此文件旨在测试 Emboss 处理**复杂偏移量计算**的能力，特别是当结构体中包含多个连续的、紧密打包的字段时。文件注释明确指出，这种情况会给代码生成器带来压力，需要进行**公共子表达式消除（Common Subexpression Elimination, CSE）**，否则生成的代码在没有优化的情况下会非常慢。这表明 Emboss 编译器在处理字段偏移量时会进行复杂的计算和优化。

2.  **全局属性**:
    *   `[$default byte_order: "BigEndian"]`: 设置默认的字节序为大端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Length`**:
    *   定义了一个简单的结构体 `Length`，包含一个 1 字节的无符号整数 `length`。这个结构体用于表示后续数据块的长度。

4.  **`struct Data`**:
    *   定义了一个结构体 `Data`，包含一个 `Length` 类型的字段 `length` 和一个动态大小的 `UInt:8` 数组 `data`。
    *   `0 [+1] Length length`: 在偏移量 0 处，一个 1 字节的 `Length` 字段。
    *   `1 [+length.length] UInt:8[] data`: 在偏移量 1 处，一个 `UInt:8` 数组。其大小由 `length` 字段的 `length` 成员的值决定。这是一种常见的模式，用于表示一个长度前缀的数据块。

5.  **`struct PackedFields`**: 这是此文件的核心，展示了复杂的偏移量计算。它包含多个 `Length` 和 `Data` 字段，它们紧密地排列在一起，并且后续字段的偏移量依赖于前面字段的动态大小。

    *   **`0 [+1] Length length1 (l1)`**: 在偏移量 0 处，一个 1 字节的 `Length` 字段，别名为 `l1`。
    *   **`0 [+l1.length+1] Data data1 (d1)`**: 在偏移量 0 处，一个 `Data` 字段，别名为 `d1`。它的起始偏移量是 0，但其大小是 `l1.length + 1`（`l1.length` 是数据部分的长度，`+1` 是 `Length` 字段本身的长度）。这表明 `data1` 字段与 `length1` 字段是重叠的，`data1` 实际上包含了 `length1` 字段和其后的数据。
    *   **`let o1 = d1.$size_in_bytes`**: 定义了一个计算字段 `o1`，其值为 `d1` 字段的总大小（以字节为单位）。`$size_in_bytes` 是 Emboss 内置的一个属性，用于获取字段的实际大小。
    *   **`o1 [+1] Length length2 (l2)`**: 在偏移量 `o1` 处，一个 1 字节的 `Length` 字段，别名为 `l2`。这意味着 `length2` 紧接着 `data1` 之后。
    *   **`o1 [+l2.length+1] Data data2 (d2)`**: 在偏移量 `o1` 处，一个 `Data` 字段，别名为 `d2`。同样，它与 `length2` 重叠，并包含 `length2` 及其后的数据。
    *   **`let o2 = o1 + d2.$size_in_bytes`**: 定义 `o2`，其值为 `o1` 加上 `d2` 的总大小。
    *   **重复模式**: 这种模式重复了多次，定义了 `length3`、`data3`、`length4`、`data4` 等等，直到 `data6`。每个后续字段的偏移量都依赖于前面字段的动态大小。

**总结：**

`complex_offset.emb` 文件是 Emboss 在处理复杂数据结构时的一个高级用例。它展示了：
*   如何定义长度前缀的数据块。
*   如何使用 `let` 表达式来计算动态偏移量。
*   如何利用 `$size_in_bytes` 属性来获取字段的实际大小。
*   Emboss 编译器在处理这种复杂偏移量计算时所面临的挑战，以及它需要进行的优化（如 CSE）以确保生成的代码高效。

这种能力在解析复杂的文件格式或网络协议时非常有用，因为这些格式通常包含可变长度的数据块，并且这些数据块的布局是紧密打包的。

### 8. `testdata/complex_structure.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Relatively complex structure intended for use in fuzz testing.
--
-- Note that field names are intentionally very short; this helps American
-- Fuzzy Lop (go/afl) find new code paths more quickly.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss_test"]


bits RegisterLayout:
  0 [+8]  Int   x
  0 [+4]  UInt  l
  4 [+4]  UInt  h


struct ArrayElement:
  0 [+1]  RegisterLayout  a


struct Complex:
  0 [+1]         UInt               s
  1 [+8]         UInt               u
  1 [+8]         Int                i
  1 [+8]         Bcd                b
  1 [+s*4]       ArrayElement[4][]  a
  1 [+1]  bits:
    0 [+8]       UInt               a0
    7 [+1]       Flag               s0
    0 [+4]       Int                l0
    4 [+4]       Int                h0

  2 [+1]         ArrayElement       e1
  if a0 >= 0x80:
    3 [+1]       ArrayElement       e2

  if a0 < 0x80:
    3 [+1]       Bcd                b2

  if b2 > 25:
    4 [+1]       Int                e3

  if s >= 4 && (a0 >= 80 ? e3 >= 0x80 : b2 < 50):
    5 [+1]       Int                e4

  if s >= 5 && e4 > 0:
    6 [+1]       Int                e5

  if s < 2 || a0 < 4:
    1 [+1]       Int                e0
```
**文件分析：**

1.  **目的**: 如文件注释所示，这是一个相对复杂的结构体，主要用于**模糊测试（fuzz testing）**。通过使用短字段名，它旨在帮助模糊测试工具（如 American Fuzzy Lop）更快地发现新的代码路径。这个文件展示了 Emboss 语言的许多高级特性，包括位域、结构体嵌套、动态大小数组、条件字段和计算字段。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`bits RegisterLayout`**:
    *   定义了一个名为 `RegisterLayout` 的位域，总大小为 8 位（1 字节）。
    *   它展示了位域中字段的重叠定义：
        *   `0 [+8] Int x`: 在位 0 处，一个 8 位的有符号整数 `x`。
        *   `0 [+4] UInt l`: 在位 0 处，一个 4 位的无符号整数 `l`。
        *   `4 [+4] UInt h`: 在位 4 处，一个 4 位的无符号整数 `h`。
    *   这意味着 `x` 字段覆盖了整个 8 位，而 `l` 和 `h` 字段则分别占据了 `x` 的低 4 位和高 4 位。这在描述寄存器或位掩码时非常常见。

4.  **`struct ArrayElement`**:
    *   定义了一个简单的结构体 `ArrayElement`，包含一个 `RegisterLayout` 类型的字段 `a`。

5.  **`struct Complex`**: 这是此文件的核心，展示了 Emboss 的复杂特性。

    *   **基本字段**:
        *   `0 [+1] UInt s`: 在偏移量 0 处，一个 1 字节的无符号整数 `s`。
        *   `1 [+8] UInt u`: 在偏移量 1 处，一个 8 字节的无符号整数 `u`。
        *   `1 [+8] Int i`: 在偏移量 1 处，一个 8 字节的有符号整数 `i`。与 `u` 重叠。
        *   `1 [+8] Bcd b`: 在偏移量 1 处，一个 8 字节的 BCD 字段 `b`。与 `u` 和 `i` 重叠。这展示了在相同偏移量处定义不同类型字段的能力，可能用于表示联合体或多态数据。

    *   **动态大小数组**:
        *   `1 [+s*4] ArrayElement[4][] a`: 在偏移量 1 处，一个 `ArrayElement` 类型的数组 `a`。
            *   `[+s*4]` 表示数组的总大小是 `s` 字段的值乘以 4。
            *   `ArrayElement[4][]` 表示数组的每个元素是 `ArrayElement` 类型，并且数组的元素数量是 4。
            *   **注意**: 这里的 `[4][]` 语法可能表示一个固定大小的数组，其总大小由 `s*4` 决定，或者是一个动态大小的数组，其元素数量由 `s*4` 除以 `ArrayElement` 的大小来计算。考虑到 `ArrayElement` 的大小是 1 字节，`s*4` 字节的总大小意味着数组将包含 `s*4` 个 `ArrayElement`。

    *   **匿名位域**:
        *   `1 [+1] bits:`: 在偏移量 1 处，一个 1 字节（8 位）的匿名位域。
            *   `0 [+8] UInt a0`: 在位 0 处，一个 8 位的无符号整数 `a0`。
            *   `7 [+1] Flag s0`: 在位 7 处，一个 1 位的 `Flag` `s0`。
            *   `0 [+4] Int l0`: 在位 0 处，一个 4 位的有符号整数 `l0`。
            *   `4 [+4] Int h0`: 在位 4 处，一个 4 位的有符号整数 `h0`。
        *   这个匿名位域与 `u`、`i`、`b` 和 `a` 字段重叠，进一步增加了结构的复杂性。

    *   **条件字段 (`if` 语句)**: Emboss 支持根据其他字段的值来有条件地包含字段。
        *   `2 [+1] ArrayElement e1`: 在偏移量 2 处，一个 `ArrayElement` 类型的字段 `e1`。
        *   `if a0 >= 0x80:`: 如果 `a0` 字段的值大于或等于 0x80，则包含以下字段：
            *   `3 [+1] ArrayElement e2`: 在偏移量 3 处，一个 `ArrayElement` 类型的字段 `e2`。
        *   `if a0 < 0x80:`: 如果 `a0` 字段的值小于 0x80，则包含以下字段：
            *   `3 [+1] Bcd b2`: 在偏移量 3 处，一个 `Bcd` 类型的字段 `b2`。
        *   `if b2 > 25:`: 如果 `b2` 字段的值大于 25，则包含以下字段：
            *   `4 [+1] Int e3`: 在偏移量 4 处，一个 `Int` 类型的字段 `e3`。
        *   `if s >= 4 && (a0 >= 80 ? e3 >= 0x80 : b2 < 50):`: 这是一个更复杂的条件，结合了逻辑运算符和三元运算符。
            *   `5 [+1] Int e4`: 在偏移量 5 处，一个 `Int` 类型的字段 `e4`。
        *   `if s >= 5 && e4 > 0:`:
            *   `6 [+1] Int e5`: 在偏移量 6 处，一个 `Int` 类型的字段 `e5`。
        *   `if s < 2 || a0 < 4:`:
            *   `1 [+1] Int e0`: 在偏移量 1 处，一个 `Int` 类型的字段 `e0`。注意，这个字段的偏移量是 1，这意味着它与 `u`、`i`、`b` 和匿名位域重叠。

**总结：**

`complex_structure.emb` 文件是一个非常全面的 Emboss 特性演示，它展示了如何构建高度复杂和动态的数据结构。其关键点包括：
*   **字段重叠**: 多个字段可以共享相同的起始偏移量，这在处理联合体或多态数据时非常有用。
*   **动态大小和偏移量**: 字段的大小和偏移量可以由其他字段的值或复杂的表达式来决定。
*   **条件字段**: 根据运行时条件包含或排除字段，这使得数据结构能够适应不同的协议版本或配置。
*   **位域和嵌套**: 允许在位级别上精确控制数据布局，并且位域可以嵌套。

这种复杂性对于模糊测试来说是理想的，因为它能够生成各种有效和无效的输入，从而发现代码中的潜在错误和漏洞。

### 9. `testdata/condition.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct BasicConditional:
  0 [+1]    UInt  x
  if x == 0:
    1 [+1]  UInt  xc


struct NegativeConditional:
  0 [+1]    UInt  x
  if x != 0:
    1 [+1]  UInt  xc


struct ConditionalAndUnconditionalOverlappingFinalField:
  0 [+1]    UInt  x
  if x == 0:
    1 [+1]  UInt  xc

  1 [+1]    UInt  z


struct ConditionalBasicConditionalFieldFirst:
  if x == 0:
    0 [+1]  UInt  xc

  1 [+1]    UInt  x


struct ConditionalAndDynamicLocation:
  0 [+1]    UInt  x
  2 [+1]    UInt  y
  if x == 0:
    y [+1]  UInt  xc


struct ConditionUsesMinInt:
  0 [+1]    Int  x
  if x - 0x7fff_ffff_ffff_ff80 == -0x8000_0000_0000_0000:
    1 [+1]  UInt  xc


struct NestedConditional:
  0 [+1]    UInt  x
  if x == 0:
    1 [+1]  UInt  xc

  if xc == 0:
    2 [+1]  UInt  xcc


struct CorrectNestedConditional:
  0 [+1]    UInt  x
  if x == 0:
    1 [+1]  UInt  xc

  if x == 0 && xc == 0:
    2 [+1]  UInt  xcc


struct AlwaysFalseCondition:
  0 [+1]    UInt  x
  if false:
    1 [+1]  UInt  xc


struct OnlyAlwaysFalseCondition:
  if false:
    0 [+1]  UInt  xc


struct EmptyStruct:
  -- Empty structure.


struct AlwaysFalseConditionDynamicSize:
  0 [+1]    UInt  x
  x [+1]    UInt  y
  if false:
    1 [+1]  UInt  xc


struct ConditionDoesNotContributeToSize:
  0 [+1]    UInt  x
  if x == 0:
    1 [+1]  UInt  xc
  2 [+1]    UInt  y


enum OnOff:
  OFF = 0
  ON  = 1


struct EnumCondition:
  0 [+1]    OnOff  x
  if x == OnOff.ON:
    1 [+1]  UInt   xc
  if x > OnOff.OFF:
    1 [+1]  UInt   xc2


struct NegativeEnumCondition:
  0 [+1]    OnOff  x
  if x != OnOff.ON:
    1 [+1]  UInt   xc


struct LessThanCondition:
  0 [+1]    UInt  x
  if x < 5:
    1 [+1]  UInt  xc


struct LessThanOrEqualCondition:
  0 [+1]    UInt  x
  if x <= 5:
    1 [+1]  UInt  xc


struct GreaterThanOrEqualCondition:
  0 [+1]    UInt  x
  if x >= 5:
    1 [+1]  UInt  xc


struct GreaterThanCondition:
  0 [+1]    UInt  x
  if x > 5:
    1 [+1]  UInt  xc


struct RangeCondition:
  0 [+1]    UInt  x
  1 [+1]    UInt  y
  if 5 < x <= y < 10:
    2 [+1]  UInt  xc


struct ReverseRangeCondition:
  0 [+1]    UInt  x
  1 [+1]    UInt  y
  if 10 > y >= x > 5:
    2 [+1]  UInt  xc


struct AndCondition:
  0 [+1]    UInt  x
  1 [+1]    UInt  y
  if x == 5 && y == 5:
    2 [+1]  UInt  xc


struct OrCondition:
  0 [+1]    UInt  x
  1 [+1]    UInt  y
  if x == 5 || y == 5:
    2 [+1]  UInt  xc


struct ChoiceCondition:
  0 [+1]    enum  field:
    USE_X = 1
    USE_Y = 2

  1 [+1]    UInt  x
  2 [+1]    UInt  y
  if (field == Field.USE_X ? x : y) == 5:
    3 [+1]  UInt  xyc


struct ContainsBits:
  0 [+1]  bits:
    7 [+1]  UInt  has_top
    0 [+1]  UInt  has_bottom


struct ContainsContainsBits:
  0 [+1]    ContainsBits  condition
  # TODO(bolms): allow Flags to be used as booleans in conditions.
  if condition.has_top == 1:
    1 [+1]  UInt          top


struct ConditionalInline:
  0 [+1]    UInt      payload_id

  if payload_id == 0:
    1 [+3]  struct  type_0:
      0 [+1]  UInt  a
      1 [+1]  UInt  b
      2 [+1]  UInt  c

  if payload_id == 1:
    1 [+3]  struct  type_1:
      0 [+1]  UInt  a
      1 [+1]  UInt  b
      2 [+1]  UInt  c


struct ConditionalAnonymous:
  0 [+1]  UInt  x
  if x > 10:
    1 [+1]  bits:
      0 [+1]  UInt  low
      if low == 1:
        3 [+2]  UInt  mid
      7 [+1]  UInt  high


struct ConditionalOnFlag:
  0 [+1]  bits:
    0 [+1]  Flag  enabled
  if enabled:
    1 [+1]  UInt  value
```
**文件分析：**

1.  **目的**: 此文件是 Emboss 中条件字段（Conditional Fields）的综合测试用例。条件字段允许根据其他字段的值或复杂的表达式来决定是否包含某个字段。这在处理可变格式的数据（如协议消息或文件头）时非常有用，因为不同的消息类型或版本可能包含不同的字段。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct BasicConditional`**:
    *   `0 [+1] UInt x`: 一个 1 字节的无符号整数 `x`。
    *   `if x == 0: 1 [+1] UInt xc`: 如果 `x` 的值为 0，则在偏移量 1 处包含一个 1 字节的无符号整数 `xc`。这是最基本的条件字段用法。

4.  **`struct NegativeConditional`**:
    *   `0 [+1] UInt x`: 一个 1 字节的无符号整数 `x`。
    *   `if x != 0: 1 [+1] UInt xc`: 如果 `x` 的值不为 0，则在偏移量 1 处包含 `xc`。

5.  **`struct ConditionalAndUnconditionalOverlappingFinalField`**:
    *   `0 [+1] UInt x`: 一个 1 字节的无符号整数 `x`。
    *   `if x == 0: 1 [+1] UInt xc`: 如果 `x` 为 0，则包含 `xc`。
    *   `1 [+1] UInt z`: 在偏移量 1 处，无论条件如何，都包含一个 1 字节的无符号整数 `z`。这展示了条件字段和无条件字段可以重叠。

6.  **`struct ConditionalBasicConditionalFieldFirst`**:
    *   `if x == 0: 0 [+1] UInt xc`: 如果 `x` 为 0，则在偏移量 0 处包含 `xc`。
    *   `1 [+1] UInt x`: 在偏移量 1 处，一个 1 字节的无符号整数 `x`。这展示了条件字段可以出现在其依赖的字段之前，Emboss 编译器会正确处理依赖关系。

7.  **`struct ConditionalAndDynamicLocation`**:
    *   `0 [+1] UInt x`: 一个 1 字节的无符号整数 `x`。
    *   `2 [+1] UInt y`: 一个 1 字节的无符号整数 `y`。
    *   `if x == 0: y [+1] UInt xc`: 如果 `x` 为 0，则在 `y` 字段的偏移量处包含 `xc`。这展示了条件字段的偏移量也可以是动态的，依赖于其他字段。

8.  **`struct ConditionUsesMinInt`**:
    *   `0 [+1] Int x`: 一个 1 字节的有符号整数 `x`。
    *   `if x - 0x7fff_ffff_ffff_ff80 == -0x8000_0000_0000_0000: 1 [+1] UInt xc`: 这是一个复杂的条件表达式，用于测试 Emboss 对大整数和算术运算在条件中的支持。

9.  **`struct NestedConditional`**:
    *   `0 [+1] UInt x`: 一个 1 字节的无符号整数 `x`。
    *   `if x == 0: 1 [+1] UInt xc`: 如果 `x` 为 0，则包含 `xc`。
    *   `if xc == 0: 2 [+1] UInt xcc`: 如果 `xc` 为 0，则包含 `xcc`。这展示了嵌套条件，但需要注意的是，`xc` 只有在 `x == 0` 时才存在，因此这个条件隐含了 `x == 0`。

10. **`struct CorrectNestedConditional`**:
    *   `0 [+1] UInt x`: 一个 1 字节的无符号整数 `x`。
    *   `if x == 0: 1 [+1] UInt xc`: 如果 `x` 为 0，则包含 `xc`。
    *   `if x == 0 && xc == 0: 2 [+1] UInt xcc`: 这是一个更健壮的嵌套条件，明确地包含了所有前置条件，确保 `xc` 存在且为 0 时才包含 `xcc`。

11. **`struct AlwaysFalseCondition`**:
    *   `0 [+1] UInt x`: 一个 1 字节的无符号整数 `x`。
    *   `if false: 1 [+1] UInt xc`: 条件始终为 `false`，因此 `xc` 永远不会被包含。

12. **`struct OnlyAlwaysFalseCondition`**:
    *   `if false: 0 [+1] UInt xc`: 结构体中唯一的字段是一个永远不会被包含的条件字段。

13. **`struct EmptyStruct`**:
    *   一个空的结构体，用于测试 Emboss 对空结构体的处理。

14. **`struct AlwaysFalseConditionDynamicSize`**:
    *   `0 [+1] UInt x`: 一个 1 字节的无符号整数 `x`。
    *   `x [+1] UInt y`: 在 `x` 的值作为偏移量处，一个 1 字节的无符号整数 `y`。
    *   `if false: 1 [+1] UInt xc`: 一个永远不会被包含的条件字段。这测试了即使存在动态大小字段，条件字段的行为。

15. **`struct ConditionDoesNotContributeToSize`**:
    *   `0 [+1] UInt x`: 一个 1 字节的无符号整数 `x`。
    *   `if x == 0: 1 [+1] UInt xc`: 如果 `x` 为 0，则包含 `xc`。
    *   `2 [+1] UInt y`: 在偏移量 2 处，一个 1 字节的无符号整数 `y`。这表明条件字段的存在与否不影响后续无条件字段的偏移量。

16. **`enum OnOff`**:
    *   一个简单的枚举类型，包含 `OFF` 和 `ON`。

17. **`struct EnumCondition`**:
    *   `0 [+1] OnOff x`: 一个 `OnOff` 类型的字段 `x`。
    *   `if x == OnOff.ON: 1 [+1] UInt xc`: 如果 `x` 为 `ON`，则包含 `xc`。
    *   `if x > OnOff.OFF: 1 [+1] UInt xc2`: 如果 `x` 大于 `OFF`（即 `ON`），则包含 `xc2`。这展示了枚举值在条件中的比较。

18. **`struct NegativeEnumCondition`**:
    *   `0 [+1] OnOff x`: 一个 `OnOff` 类型的字段 `x`。
    *   `if x != OnOff.ON: 1 [+1] UInt xc`: 如果 `x` 不为 `ON`，则包含 `xc`。

19. **`struct LessThanCondition`** 到 **`struct GreaterThanCondition`**:
    *   这些结构体测试了各种比较运算符（`<`, `<=`, `>=`, `>`）在条件中的使用。

20. **`struct RangeCondition`** 和 **`struct ReverseRangeCondition`**:
    *   这些结构体测试了 Emboss 对范围条件的支持，例如 `5 < x <= y < 10`。

21. **`struct AndCondition`** 和 **`struct OrCondition`**:
    *   这些结构体测试了逻辑运算符 `&&` (AND) 和 `||` (OR) 在条件中的使用。

22. **`struct ChoiceCondition`**:
    *   `0 [+1] enum field`: 一个枚举字段 `field`，用于选择使用 `x` 还是 `y`。
    *   `1 [+1] UInt x`: 一个 1 字节的无符号整数 `x`。
    *   `2 [+1] UInt y`: 一个 1 字节的无符号整数 `y`。
    *   `if (field == Field.USE_X ? x : y) == 5: 3 [+1] UInt xyc`: 这是一个复杂的三元运算符条件，根据 `field` 的值选择 `x` 或 `y` 进行比较。

23. **`struct ContainsBits`**:
    *   一个包含位字段的简单位域。

24. **`struct ContainsContainsBits`**:
    *   `0 [+1] ContainsBits condition`: 一个 `ContainsBits` 类型的字段 `condition`。
    *   `if condition.has_top == 1: 1 [+1] UInt top`: 如果 `condition` 中的 `has_top` 位为 1，则包含 `top` 字段。这展示了如何使用位域中的位作为条件。

25. **`struct ConditionalInline`**:
    *   `0 [+1] UInt payload_id`: 一个 1 字节的无符号整数 `payload_id`。
    *   `if payload_id == 0: 1 [+3] struct type_0:`: 如果 `payload_id` 为 0，则包含一个内联定义的结构体 `type_0`。
    *   `if payload_id == 1: 1 [+3] struct type_1:`: 如果 `payload_id` 为 1，则包含一个内联定义的结构体 `type_1`。这展示了条件地包含不同类型的内联结构体。

26. **`struct ConditionalAnonymous`**:
    *   `0 [+1] UInt x`: 一个 1 字节的无符号整数 `x`。
    *   `if x > 10: 1 [+1] bits:`: 如果 `x` 大于 10，则包含一个匿名位域。
        *   `0 [+1] UInt low`: 位域中的 `low` 字段。
        *   `if low == 1: 3 [+2] UInt mid`: 如果 `low` 为 1，则在位域内部包含 `mid` 字段。这展示了位域内部的嵌套条件。
        *   `7 [+1] UInt high`: 位域中的 `high` 字段。

27. **`struct ConditionalOnFlag`**:
    *   `0 [+1] bits: 0 [+1] Flag enabled`: 一个位域，其中包含一个 `Flag` 类型的 `enabled` 字段。
    *   `if enabled: 1 [+1] UInt value`: 如果 `enabled` 标志为真，则包含 `value` 字段。这展示了直接使用 `Flag` 类型作为条件。

**总结：**

`condition.emb` 文件全面展示了 Emboss 中条件字段的强大功能和灵活性。它涵盖了：
*   基于数值、枚举和位字段的简单和复杂条件。
*   逻辑运算符和三元运算符在条件中的使用。
*   条件字段的动态偏移量。
*   条件字段与无条件字段的重叠。
*   嵌套条件和内联结构体。

这些特性使得 Emboss 能够精确地描述和解析具有复杂、可变结构的数据格式，这在许多二进制数据中非常有用。

### 10. `testdata/cpp_namespace.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test .emb to ensure that the generated type ends up in the given namespace
-- when the [(cpp) namespace] attribute is set to a valid value with no leading
-- "::".

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test::no_leading_double_colon"]


enum Foo:
  VALUE = 11
```
**文件分析：**

1.  **目的**: 此文件旨在测试 Emboss 的 `[(cpp) namespace]` 属性，特别是当其值是一个**没有前导 `::`** 的有效命名空间时，确保生成的 C++ 类型（这里是一个枚举）能够正确地放置在指定的命名空间中。这与之前分析的 `absolute_cpp_namespace.emb` 文件形成对比，后者使用了绝对命名空间。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test::no_leading_double_colon"]`: 这是此文件的核心。它指定生成的 C++ 代码将位于 `emboss::test::no_leading_double_colon` 命名空间下。
        *   **关键点**: 注意这里没有前导的 `::`。这意味着这个命名空间是**相对的**。如果这个 Emboss 文件被包含在另一个具有命名空间的 Emboss 模块中，那么 `Foo` 枚举最终的 C++ 命名空间将是父命名空间加上 `emboss::test::no_leading_double_colon`。然而，在这个独立的测试文件中，它将直接生成在 `emboss::test::no_leading_double_colon` 命名空间下。

3.  **`enum Foo`**:
    *   定义了一个名为 `Foo` 的枚举类型。
    *   `VALUE = 11`: 枚举中包含一个值为 11 的 `VALUE` 成员。

**总结：**

`cpp_namespace.emb` 文件验证了 Emboss 在生成 C++ 代码时，如何处理没有前导 `::` 的 `[(cpp) namespace]` 属性。这对于组织大型项目中的生成代码非常重要，允许开发者将相关的 Emboss 类型放置在逻辑上对应的 C++ 命名空间中，从而避免命名冲突并提高代码的可读性。

### 11. `testdata/dynamic_size.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct Message:
  0   [+1]    UInt         header_length (h)
  1   [+1]    UInt         message_length (m)
  2   [+h-2]  UInt:8[h-2]  padding
  h   [+m]    UInt:8[m]    message
  h+m [+4]    UInt         crc32


struct Image:
  0 [+1]         UInt                size
  1 [+3*5*size]  UInt:8[3][5][size]  pixels


struct TwoRegions:
  # Fields are listed in reverse order to exercise a specific part of
  # header_generator.py.
  3       [+1]              UInt                   b_end
  2       [+1]              UInt                   b_start
  1       [+1]              UInt                   a_size
  0       [+1]              UInt                   a_start
  a_start [+a_size]         UInt:8[a_size]         region_a
  b_start [+b_end-b_start]  UInt:8[b_end-b_start]  region_b


struct MultipliedSize:
  0 [+1]    UInt         width (w)
  1 [+1]    UInt         height (h)
  # Used to test that w*h is not performed with 8-bit arithmetic.
  2 [+w*h]  UInt:8[w*h]  data


struct NegativeTermsInSizes:
  0 [+1]        UInt             a
  1 [+1]        UInt             b
  2 [+1]        UInt             c
  # Used to test that the pruning logic for Size() doesn't miss anything.
  3 [+a-b-3]    UInt:8[a-b-3]    a_minus_b
  3 [+a-2*b-3]  UInt:8[a-2*b-3]  a_minus_2b
  3 [+a-b-c-3]  UInt:8[a-b-c-3]  a_minus_b_minus_c
  3 [+7-a]      UInt:8[7-a]      ten_minus_a
  3 [+a-2*c-3]  UInt:8[a-2*c-3]  a_minus_2c
  3 [+a-c-3]    UInt:8[a-c-3]    a_minus_c


struct NegativeTermInLocation:
  0 [+1]     UInt  a
  10-a [+1]  UInt  b


struct ChainedSize:
  0 [+1]  UInt  a
  a [+1]  UInt  b
  b [+1]  UInt  c
  c [+1]  UInt  d


struct FinalFieldOverlaps:
  0 [+1]  UInt  a
  1 [+4]  UInt  b
  3 [+2]  UInt  c


struct DynamicFinalFieldOverlaps:
  0   [+1]  UInt  a
  9   [+1]  UInt  b
  a   [+2]  UInt  c
  a+1 [+1]  UInt  d


struct DynamicFieldDependsOnLaterField:
  a+1 [+1]  UInt  b
  4   [+1]  UInt  a


struct DynamicFieldDoesNotAffectSize:
  0   [+1]  UInt  a
  a   [+1]  UInt  b
  255 [+1]  UInt  c
```
**文件分析：**

1.  **目的**: 此文件是 Emboss 中**动态大小（Dynamic Size）**特性的全面测试用例。动态大小允许字段的长度或数组的元素数量由其他字段的值或复杂的表达式来决定。这对于处理可变长度的数据结构（如网络协议、文件格式）至关重要。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Message`**:
    *   `0 [+1] UInt header_length (h)`: 1 字节的 `header_length`，别名为 `h`。
    *   `1 [+1] UInt message_length (m)`: 1 字节的 `message_length`，别名为 `m`。
    *   `2 [+h-2] UInt:8[h-2] padding`: 填充字段，其大小由 `h-2` 决定。
    *   `h [+m] UInt:8[m] message`: 消息体，其起始偏移量由 `h` 决定，大小由 `m` 决定。
    *   `h+m [+4] UInt crc32`: CRC32 校验和，其起始偏移量由 `h+m` 决定。
    *   这个结构体模拟了一个典型的网络消息格式，其中头部和消息体的长度都是动态的。

4.  **`struct Image`**:
    *   `0 [+1] UInt size`: 1 字节的 `size` 字段。
    *   `1 [+3*5*size] UInt:8[3][5][size] pixels`: 像素数据，其总大小由 `3*5*size` 决定。这是一个多维数组，其中一个维度是动态的。

5.  **`struct TwoRegions`**:
    *   这个结构体中的字段是反向定义的，旨在测试 `header_generator.py` 中特定部分的逻辑。
    *   `3 [+1] UInt b_end`
    *   `2 [+1] UInt b_start`
    *   `1 [+1] UInt a_size`
    *   `0 [+1] UInt a_start`
    *   `a_start [+a_size] UInt:8[a_size] region_a`: `region_a` 的起始偏移量和大小都是动态的。
    *   `b_start [+b_end-b_start] UInt:8[b_end-b_start] region_b`: `region_b` 的起始偏移量和大小也是动态的。
    *   这展示了如何定义两个独立的、动态大小的区域，它们的布局完全由其他字段决定。

6.  **`struct MultipliedSize`**:
    *   `0 [+1] UInt width (w)`: 1 字节的 `width`，别名为 `w`。
    *   `1 [+1] UInt height (h)`: 1 字节的 `height`，别名为 `h`。
    *   `2 [+w*h] UInt:8[w*h] data`: 数据字段，其大小由 `w*h` 决定。注释指出这是为了测试 `w*h` 不会使用 8 位算术进行计算，确保即使 `w` 和 `h` 都是小值，乘积也不会溢出。

7.  **`struct NegativeTermsInSizes`**:
    *   这个结构体测试了在大小表达式中包含负项的情况。
    *   `3 [+a-b-3] UInt:8[a-b-3] a_minus_b`
    *   `3 [+a-2*b-3] UInt:8[a-2*b-3] a_minus_2b`
    *   `3 [+a-b-c-3] UInt:8[a-b-c-3] a_minus_b_minus_c`
    *   `3 [+7-a] UInt:8[7-a] ten_minus_a`
    *   `3 [+a-2*c-3] UInt:8[a-2*c-3] a_minus_2c`
    *   `3 [+a-c-3] UInt:8[a-c-3] a_minus_c`
    *   这些字段都从偏移量 3 开始，但它们的长度表达式包含减法。这测试了 Emboss 对复杂算术表达式的支持，以及在计算大小时的剪枝逻辑。

8.  **`struct NegativeTermInLocation`**:
    *   `0 [+1] UInt a`: 1 字节的 `a`。
    *   `10-a [+1] UInt b`: `b` 的起始偏移量是 `10-a`。这展示了偏移量也可以是动态的，并且可以包含负项。

9.  **`struct ChainedSize`**:
    *   `0 [+1] UInt a`
    *   `a [+1] UInt b`
    *   `b [+1] UInt c`
    *   `c [+1] UInt d`
    *   这个结构体展示了链式依赖，即一个字段的偏移量依赖于前一个字段的值，而前一个字段的值又依赖于更前一个字段的值。

10. **`struct FinalFieldOverlaps`**:
    *   `0 [+1] UInt a`
    *   `1 [+4] UInt b`
    *   `3 [+2] UInt c`: `c` 字段与 `b` 字段重叠。这测试了 Emboss 如何处理字段重叠。

11. **`struct DynamicFinalFieldOverlaps`**:
    *   `0 [+1] UInt a`
    *   `9 [+1] UInt b`
    *   `a [+2] UInt c`: `c` 的起始偏移量是 `a` 的值。
    *   `a+1 [+1] UInt d`: `d` 的起始偏移量是 `a+1`。这展示了动态偏移量字段的重叠。

12. **`struct DynamicFieldDependsOnLaterField`**:
    *   `a+1 [+1] UInt b`: `b` 的偏移量依赖于 `a`。
    *   `4 [+1] UInt a`: `a` 字段在 `b` 字段之后定义。这测试了 Emboss 对前向引用的处理。

13. **`struct DynamicFieldDoesNotAffectSize`**:
    *   `0 [+1] UInt a`
    *   `a [+1] UInt b`: `b` 的偏移量是 `a` 的值。
    *   `255 [+1] UInt c`: `c` 字段在固定偏移量 255 处。这测试了动态字段是否会影响整个结构体的大小，以及 Emboss 如何处理这种情况。

**总结：**

`dynamic_size.emb` 文件全面展示了 Emboss 在处理动态大小和偏移量方面的强大功能。它涵盖了：
*   基于其他字段值的动态长度和偏移量。
*   多维数组中的动态维度。
*   复杂算术表达式在大小和偏移量计算中的应用。
*   字段重叠和链式依赖。
*   对前向引用的支持。

这些特性使得 Emboss 能够非常灵活地描述和解析各种复杂、可变长度的二进制数据格式，这在许多低级编程和数据处理场景中都非常有用。

### 12. `testdata/enum_case.emb`

```emboss
# Copyright 2023 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]
[(cpp) $default enum_case: "kCamelCase"]

enum EnumShouty:
  [(cpp) $default enum_case: "SHOUTY_CASE"]
  FIRST                = 0
  SECOND               = 1
  TWO_WORD             = 2
  THREE_WORD_ENUM      = 4
  LONG_ENUM_VALUE_NAME = 8

enum EnumDefault:
  FIRST                = 0
  SECOND               = 1
  TWO_WORD             = 2
  THREE_WORD_ENUM      = 4
  LONG_ENUM_VALUE_NAME = 8

struct UseKCamelEnumCase:
  0 [+4] EnumDefault v
  let first = EnumDefault.FIRST
  let v_is_first = v == EnumDefault.FIRST

enum EnumShoutyAndKCamel:
  [(cpp) $default enum_case: "SHOUTY_CASE, kCamelCase"]
  FIRST                = 0
  SECOND               = 1
  TWO_WORD             = 2
  THREE_WORD_ENUM      = 4
  LONG_ENUM_VALUE_NAME = 8

enum EnumMixed:
  -- Tests mixing various `enum_case` values in the same enum definition.
  FIRST                = 0  [(cpp) enum_case: "SHOUTY_CASE, kCamelCase"]
  SECOND               = 1  [(cpp) enum_case: "SHOUTY_CASE"]
  TWO_WORD             = 2
      [(cpp) enum_case: "kCamelCase"]
  THREE_WORD_ENUM      = 4
      [(cpp) enum_case: "kCamelCase, SHOUTY_CASE"]
  LONG_ENUM_VALUE_NAME = 8
```
**文件分析：**

1.  **目的**: 此文件主要测试 Emboss 中 `enum_case` 属性的使用，该属性允许开发者控制生成的 C++ 代码中枚举值的命名约定（例如，`SHOUTY_CASE`、`kCamelCase`）。这对于保持生成代码与现有 C++ 代码库的命名风格一致性非常重要。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。
    *   `[(cpp) $default enum_case: "kCamelCase"]`: **这是此文件的关键点之一。** 它设置了全局默认的 C++ 枚举值命名约定为 `kCamelCase`。这意味着除非被特定枚举或枚举值覆盖，否则所有生成的枚举值都将遵循 `kCamelCase` 约定。

3.  **`enum EnumShouty`**:
    *   `[(cpp) $default enum_case: "SHOUTY_CASE"]`: 这个枚举定义了一个**局部默认**的 `enum_case` 属性，将其覆盖为 `SHOUTY_CASE`。因此，`EnumShouty` 中的所有枚举值（`FIRST`、`SECOND` 等）在生成的 C++ 代码中都将是全大写并使用下划线分隔的 `SHOUTY_CASE` 格式。

4.  **`enum EnumDefault`**:
    *   这个枚举没有指定 `enum_case` 属性。因此，它将继承全局默认的 `enum_case` 设置，即 `kCamelCase`。这意味着 `EnumDefault` 中的枚举值在生成的 C++ 代码中将是 `kFirst`、`kSecond` 等 `kCamelCase` 格式。

5.  **`struct UseKCamelEnumCase`**:
    *   `0 [+4] EnumDefault v`: 包含一个 `EnumDefault` 类型的字段 `v`。
    *   `let first = EnumDefault.FIRST`: 定义了一个计算字段 `first`，其值为 `EnumDefault.FIRST`。
    *   `let v_is_first = v == EnumDefault.FIRST`: 定义了一个计算字段 `v_is_first`，用于比较 `v` 和 `EnumDefault.FIRST`。
    *   这个结构体用于测试在 Emboss 代码中引用 `kCamelCase` 风格的枚举值。

6.  **`enum EnumShoutyAndKCamel`**:
    *   `[(cpp) $default enum_case: "SHOUTY_CASE, kCamelCase"]`: 这个枚举指定了两种 `enum_case` 格式。这意味着生成的 C++ 代码将为每个枚举值生成两种形式的常量，例如 `SHOUTY_CASE` 和 `kCamelCase`。这在需要同时支持两种命名约定的场景中非常有用。

7.  **`enum EnumMixed`**:
    *   这个枚举旨在测试在同一个枚举定义中混合使用不同的 `enum_case` 值。
    *   `FIRST = 0 [(cpp) enum_case: "SHOUTY_CASE, kCamelCase"]`: `FIRST` 值将同时生成 `SHOUTY_CASE` 和 `kCamelCase` 两种形式。
    *   `SECOND = 1 [(cpp) enum_case: "SHOUTY_CASE"]`: `SECOND` 值将只生成 `SHOUTY_CASE` 形式。
    *   `TWO_WORD = 2 [(cpp) enum_case: "kCamelCase"]`: `TWO_WORD` 值将只生成 `kCamelCase` 形式。
    *   `THREE_WORD_ENUM = 4 [(cpp) enum_case: "kCamelCase, SHOUTY_CASE"]`: `THREE_WORD_ENUM` 值将同时生成 `kCamelCase` 和 `SHOUTY_CASE` 两种形式。
    *   `LONG_ENUM_VALUE_NAME = 8`: `LONG_ENUM_VALUE_NAME` 值没有指定 `enum_case`，因此它将继承全局默认的 `kCamelCase`。

**总结：**

`enum_case.emb` 文件详细展示了 Emboss 如何通过 `enum_case` 属性来控制生成的 C++ 枚举值的命名约定。它提供了：
*   全局默认设置。
*   枚举级别的覆盖。
*   单个枚举值级别的覆盖。
*   同时生成多种命名约定的能力。

这种灵活性使得 Emboss 能够更好地适应不同的 C++ 代码风格和项目需求，从而提高生成代码的可用性和可维护性。

### 13. `testdata/enum.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]

struct Constants:
  let sprocket = 1
  let geegaw = 2

enum Kind:
  WIDGET                = 0
  SPROCKET              = Constants.sprocket
  GEEGAW                = Constants.geegaw
  COMPUTED              = Constants.geegaw+Constants.sprocket
  LARGE_VALUE           = 2000
  DUPLICATE_LARGE_VALUE = LARGE_VALUE
  MAX32BIT              = 4294967295
  MAX64BIT              = 0x1_0000_0000_0000_0000-1


enum Signed:
  MIN64BIT = -0x8000_0000_0000_0000
  MAX64BIT = 0x8000_0000_0000_0000-1


enum OnlyShortValues:
  ZERO = 0
  ONE  = 1


enum OnlyShortSignedValues:
  ZERO         = 0
  NEGATIVE_ONE = -1


enum ExplicitlySigned:
  [is_signed: true]
  ZERO = 0


enum ExplicitlySized64:
  [maximum_bits: 64]
  ZERO = 0


enum ExplicitlySized32:
  [maximum_bits: 32]
  ZERO = 0


enum ExplicitlySized16:
  [maximum_bits: 16]
  ZERO = 0


enum ExplicitlySized8:
  [maximum_bits: 8]
  ZERO = 0


enum ExplicitlySized12:
  [maximum_bits: 12]
  ZERO = 0


enum ExplicitlySizedAndSigned:
  [maximum_bits: 32]
  [is_signed: true]
  ZERO = 0


struct ManifestEntry:
  0 [+1]     Kind  kind
  1 [+4]     UInt  count
  5 [+4]     Kind  wide_kind
  9 [+5]  bits:
    4 [+32]  Kind  wide_kind_in_bits


struct StructContainingEnum:
  enum Status:
    OK      = 0x00
    FAILURE = 0x01
  0 [+1] UInt bar
```
**文件分析：**

1.  **目的**: 此文件全面测试了 Emboss 中枚举（`enum`）的各种特性，包括：
    *   枚举值的定义方式（直接赋值、引用常量、计算）。
    *   大数值和负数值的枚举。
    *   显式指定枚举的符号性（`is_signed`）和最大位宽（`maximum_bits`）。
    *   在结构体和位域中使用枚举。
    *   在结构体内部定义嵌套枚举。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Constants`**:
    *   定义了一个简单的结构体，其中包含两个 `let` 表达式定义的常量 `sprocket` 和 `geegaw`。这些常量将在后续的枚举定义中被引用。

4.  **`enum Kind`**:
    *   这是一个功能丰富的枚举，展示了多种枚举值定义方式：
        *   `WIDGET = 0`: 直接赋值。
        *   `SPROCKET = Constants.sprocket`: 引用 `Constants` 结构体中的 `sprocket` 常量。
        *   `GEEGAW = Constants.geegaw`: 引用 `Constants` 结构体中的 `geegaw` 常量。
        *   `COMPUTED = Constants.geegaw+Constants.sprocket`: 通过表达式计算枚举值。
        *   `LARGE_VALUE = 2000`: 普通数值。
        *   `DUPLICATE_LARGE_VALUE = LARGE_VALUE`: 引用另一个枚举值。
        *   `MAX32BIT = 4294967295`: 32 位无符号整数的最大值。
        *   `MAX64BIT = 0x1_0000_0000_0000_0000-1`: 64 位无符号整数的最大值。
    *   这个枚举展示了 Emboss 对各种数值类型和表达式的支持。

5.  **`enum Signed`**:
    *   `MIN64BIT = -0x8000_0000_0000_0000`: 64 位有符号整数的最小值。
    *   `MAX64BIT = 0x8000_0000_0000_0000-1`: 64 位有符号整数的最大值。
    *   这个枚举测试了 Emboss 对负数和 64 位有符号整数的支持。

6.  **`enum OnlyShortValues`** 和 **`enum OnlyShortSignedValues`**:
    *   这些枚举包含小数值，用于测试 Emboss 在没有显式指定位宽时，如何根据枚举值的范围自动推断其最小位宽。

7.  **`enum ExplicitlySigned`**:
    *   `[is_signed: true]`: 显式指定枚举为有符号类型。即使枚举值是 0，这个属性也会强制生成有符号的 C++ 枚举。

8.  **`enum ExplicitlySized64`** 到 **`enum ExplicitlySized12`**:
    *   这些枚举通过 `[maximum_bits: N]` 属性显式指定了枚举的最大位宽。这允许开发者精确控制生成的 C++ 枚举类型的大小，即使枚举值本身很小。

9.  **`enum ExplicitlySizedAndSigned`**:
    *   `[maximum_bits: 32]` 和 `[is_signed: true]`: 同时指定了最大位宽和符号性。

10. **`struct ManifestEntry`**:
    *   `0 [+1] Kind kind`: 1 字节的 `Kind` 枚举字段。
    *   `1 [+4] UInt count`: 4 字节的无符号整数。
    *   `5 [+4] Kind wide_kind`: 4 字节的 `Kind` 枚举字段。
    *   `9 [+5] bits: 4 [+32] Kind wide_kind_in_bits`: 在一个 5 字节的位域中，定义了一个 32 位的 `Kind` 枚举字段。
    *   这个结构体展示了如何在结构体和位域中嵌入枚举类型。

11. **`struct StructContainingEnum`**:
    *   `enum Status:`: 在结构体内部定义了一个嵌套枚举 `Status`。
        *   `OK = 0x00`
        *   `FAILURE = 0x01`
    *   `0 [+1] UInt bar`: 一个 1 字节的无符号整数 `bar`。
    *   这展示了 Emboss 支持在结构体内部定义枚举，这有助于将相关的枚举类型与它们所属的结构体进行逻辑上的绑定。

**总结：**

`enum.emb` 文件全面测试了 Emboss 对枚举类型的强大支持，包括：
*   灵活的枚举值定义方式。
*   对大数值和负数值的支持。
*   通过属性精确控制枚举的符号性和位宽。
*   在结构体和位域中无缝集成枚举。
*   支持嵌套枚举。

这些特性使得 Emboss 能够有效地描述和处理各种二进制数据格式中常见的枚举值，从而提高代码的可读性和可维护性。

### 14. `testdata/explicit_sizes.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test structs for arrays of Ints, UInts, and enums.
# TODO(bolms): Arrays of bit-level entities directly in structs.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


bits SizedUIntArrays:
  0  [+8]   UInt:4[2]   one_nibble
  8  [+16]  UInt:8[2]   two_nibble
  24 [+32]  UInt:16[2]  four_nibble


bits SizedIntArrays:
  0  [+8]   Int:4[2]   one_nibble
  8  [+16]  Int:8[2]   two_nibble
  24 [+32]  Int:16[2]  four_nibble


bits SizedEnumArrays:
  0  [+8]   Enum:4[2]   one_nibble
  8  [+16]  Enum:8[2]   two_nibble
  24 [+32]  Enum:16[2]  four_nibble


struct BitArrayContainer:
  0 [+7]  SizedUIntArrays  uint_arrays


enum Enum:
  VALUE1        = 1
  VALUE10       = 10
  VALUE100      = 100
  VALUE1000     = 1000
  VALUE10000    = 10000
  VALUE100000   = 100000
  VALUE1000000  = 1000000
  VALUE10000000 = 10000000
```
**文件分析：**

1.  **目的**: 此文件主要测试 Emboss 中**显式指定大小的数组**，特别是针对 `Int`、`UInt` 和 `enum` 类型。它展示了如何在位域中定义这些数组，以及如何控制数组元素的位宽。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`bits SizedUIntArrays`**:
    *   定义了一个名为 `SizedUIntArrays` 的位域。
    *   `0 [+8] UInt:4[2] one_nibble`: 在位 0 处，一个 8 位的 `UInt:4` 数组，包含 2 个元素。每个元素是 4 位的无符号整数。总共 2 * 4 = 8 位。
    *   `8 [+16] UInt:8[2] two_nibble`: 在位 8 处，一个 16 位的 `UInt:8` 数组，包含 2 个元素。每个元素是 8 位的无符号整数。总共 2 * 8 = 16 位。
    *   `24 [+32] UInt:16[2] four_nibble`: 在位 24 处，一个 32 位的 `UInt:16` 数组，包含 2 个元素。每个元素是 16 位的无符号整数。总共 2 * 16 = 32 位。
    *   这个位域展示了如何在位域中定义固定大小的无符号整数数组，并显式指定每个元素的位宽。

4.  **`bits SizedIntArrays`**:
    *   与 `SizedUIntArrays` 类似，但测试的是有符号整数数组 (`Int:4`、`Int:8`、`Int:16`)。

5.  **`bits SizedEnumArrays`**:
    *   与 `SizedUIntArrays` 类似，但测试的是枚举数组 (`Enum:4`、`Enum:8`、`Enum:16`)。这里 `Enum` 是后面定义的枚举类型。

6.  **`struct BitArrayContainer`**:
    *   `0 [+7] SizedUIntArrays uint_arrays`: 包含一个 `SizedUIntArrays` 类型的字段 `uint_arrays`。注意，这里 `SizedUIntArrays` 的总大小是 8 + 16 + 32 = 56 位（7 字节），所以 `[+7]` 是正确的。这个结构体展示了如何在结构体中嵌入位域。

7.  **`enum Enum`**:
    *   定义了一个名为 `Enum` 的枚举，包含一系列不同大小的枚举值。这个枚举被 `SizedEnumArrays` 位域中的数组所使用。

**总结：**

`explicit_sizes.emb` 文件详细展示了 Emboss 如何处理具有显式大小和位宽的数组，特别是在位域中。它强调了：
*   在位域中定义固定大小的整数和枚举数组。
*   通过 `Type:BitWidth` 语法精确控制数组元素的位宽。
*   在结构体中嵌入包含这些数组的位域。

这种能力对于描述和操作那些在位级别上具有精确布局的二进制数据非常重要，例如硬件寄存器、通信协议中的位字段等。

### 15. `testdata/float.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test struct for IEEE floats.

[(cpp) namespace: "emboss::test"]


struct Floats:
  0 [+4]  Float  float_little_endian
    [byte_order: "LittleEndian"]

  4 [+4]  Float  float_big_endian
    [byte_order: "BigEndian"]


struct Doubles:
  0 [+8]  Float  double_little_endian
    [byte_order: "LittleEndian"]

  8 [+8]  Float  double_big_endian
    [byte_order: "BigEndian"]
```
**文件分析：**

1.  **目的**: 此文件主要测试 Emboss 对 IEEE 浮点数（`Float` 类型）的支持，包括单精度浮点数（32 位）和双精度浮点数（64 位），以及在不同字节序下的行为。

2.  **全局属性**:
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Floats`**:
    *   定义了一个名为 `Floats` 的结构体，用于测试单精度浮点数。
    *   `0 [+4] Float float_little_endian [byte_order: "LittleEndian"]`: 在偏移量 0 处，一个 4 字节的 `Float` 类型字段 `float_little_endian`，并显式指定其字节序为小端序。
    *   `4 [+4] Float float_big_endian [byte_order: "BigEndian"]`: 在偏移量 4 处，一个 4 字节的 `Float` 类型字段 `float_big_endian`，并显式指定其字节序为大端序。
    *   这展示了 Emboss 如何处理 32 位 IEEE 754 浮点数，并允许在字段级别指定字节序。

4.  **`struct Doubles`**:
    *   定义了一个名为 `Doubles` 的结构体，用于测试双精度浮点数。
    *   `0 [+8] Float double_little_endian [byte_order: "LittleEndian"]`: 在偏移量 0 处，一个 8 字节的 `Float` 类型字段 `double_little_endian`，并显式指定其字节序为小端序。
    *   `8 [+8] Float double_big_endian [byte_order: "BigEndian"]`: 在偏移量 8 处，一个 8 字节的 `Float` 类型字段 `double_big_endian`，并显式指定其字节序为大端序。
    *   这展示了 Emboss 如何处理 64 位 IEEE 754 浮点数，并允许在字段级别指定字节序。

**总结：**

`float.emb` 文件验证了 Emboss 对 IEEE 754 浮点数（单精度和双精度）的全面支持，以及在不同字节序下正确解析和生成这些浮点数的能力。这对于处理包含浮点数据的二进制格式（例如，传感器数据、图像处理、科学计算数据）非常重要。

### 16. `testdata/imported.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct Inner:
  0 [+8]  UInt  value
```
**文件分析：**

1.  **目的**: 此文件本身非常简单，它定义了一个名为 `Inner` 的结构体。它的主要目的是作为**可导入的模块**，供其他 Emboss 文件使用。这展示了 Emboss 的模块化设计，允许开发者将数据结构定义分解到不同的文件中，并在需要时进行导入和重用。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Inner`**:
    *   `0 [+8] UInt value`: 定义了一个名为 `Inner` 的结构体，其中包含一个 8 字节的无符号整数 `value`。

**总结：**

`imported.emb` 文件本身并没有太多复杂的特性，但它在 Emboss 的模块化体系中扮演着重要的角色。它是一个简单的、可重用的数据结构定义，可以被其他 Emboss 文件通过 `import` 语句引入，从而构建更复杂的数据结构。这有助于代码的组织、重用和维护。

### 17. `testdata/importer.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# Test .emb to ensure that the import system works.
#
# The file imported_genfiles.emb is identical to imported.emb except for the
# [(cpp) namespace] attribute; it is used to ensure that generated .embs can be
# used by the emboss_cc_library build rule.

# These imports intentionally use names that do not match the file names, as a
# test that the file names aren't being used.

import "testdata/imported.emb" as imp
import "testdata/imported_genfiles.emb" as imp_gen

[(cpp) namespace: "emboss::test"]


struct Outer:
  0 [+8]  imp.Inner      inner
  8 [+8]  imp_gen.Inner  inner_gen
```
**文件分析：**

1.  **目的**: 此文件主要测试 Emboss 的**导入系统（import system）**。它演示了如何从其他 Emboss 文件中导入结构体定义，并在当前文件中使用它们。文件注释还特别提到了 `imported_genfiles.emb`，它用于测试 `emboss_cc_library` 构建规则是否能够使用生成的 `.emb` 文件。

2.  **导入语句**:
    *   `import "testdata/imported.emb" as imp`: 导入 `testdata/imported.emb` 文件，并将其内容（特别是 `Inner` 结构体）别名为 `imp`。
    *   `import "testdata/imported_genfiles.emb" as imp_gen`: 导入 `testdata/imported_genfiles.emb` 文件，并将其内容别名为 `imp_gen`。
    *   **关键点**: 注释强调这些导入故意使用了与文件名不匹配的别名（`imp` 和 `imp_gen`），以测试 Emboss 是否正确地使用了别名而不是文件名来引用导入的类型。

3.  **全局属性**:
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

4.  **`struct Outer`**:
    *   定义了一个名为 `Outer` 的结构体。
    *   `0 [+8] imp.Inner inner`: 在偏移量 0 处，一个 8 字节的 `imp.Inner` 类型字段 `inner`。这表明 `Outer` 结构体包含了从 `imported.emb` 导入的 `Inner` 结构体。
    *   `8 [+8] imp_gen.Inner inner_gen`: 在偏移量 8 处，一个 8 字节的 `imp_gen.Inner` 类型字段 `inner_gen`。这表明 `Outer` 结构体包含了从 `imported_genfiles.emb` 导入的 `Inner` 结构体。

**总结：**

`importer.emb` 文件是 Emboss 模块化能力的一个核心示例。它展示了：
*   如何使用 `import` 语句将其他 Emboss 文件中的定义引入当前文件。
*   如何使用 `as` 关键字为导入的模块指定别名。
*   如何在当前文件中使用导入的类型（例如 `imp.Inner`）。

这种导入机制使得 Emboss 项目能够更好地组织和管理，促进了代码的重用，并允许将复杂的数据结构分解为更小、更易于管理的部分。

### 18. `testdata/importer2.emb`

```emboss
# Copyright 2023 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# Test .emb to ensure that the import system works.
#
# The file imported_genfiles.emb is identical to imported.emb except for the
# [(cpp) namespace] attribute; it is used to ensure that generated .embs can be
# used by the emboss_cc_library build rule.

# These imports intentionally use names that do not match the file names, as a
# test that the file names aren't being used.

import "testdata/importer.emb" as imp

[(cpp) namespace: "emboss::test"]


struct Outer2:
  0 [+16]  imp.Outer      outer
```
**文件分析：**

1.  **目的**: 此文件进一步测试了 Emboss 的导入系统，特别是**导入嵌套的 Emboss 结构体**。它导入了之前分析过的 `importer.emb` 文件，并在自己的结构体中使用了 `importer.emb` 中定义的 `Outer` 结构体。

2.  **导入语句**:
    *   `import "testdata/importer.emb" as imp`: 导入 `testdata/importer.emb` 文件，并将其内容别名为 `imp`。这意味着 `importer.emb` 中定义的 `Outer` 结构体现在可以通过 `imp.Outer` 来引用。

3.  **全局属性**:
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

4.  **`struct Outer2`**:
    *   定义了一个名为 `Outer2` 的结构体。
    *   `0 [+16] imp.Outer outer`: 在偏移量 0 处，一个 16 字节的 `imp.Outer` 类型字段 `outer`。这表明 `Outer2` 结构体包含了从 `importer.emb` 导入的 `Outer` 结构体。
        *   **注意**: `Outer` 结构体本身包含了两个 `Inner` 结构体，每个 `Inner` 结构体是 8 字节，所以 `Outer` 的总大小是 16 字节。这里 `[+16]` 正确地反映了 `Outer` 的大小。

**总结：**

`importer2.emb` 文件进一步巩固了 Emboss 导入系统的灵活性。它展示了：
*   可以导入包含其他导入的 Emboss 文件。
*   可以轻松地在当前文件中使用导入的复杂结构体。

这种嵌套导入的能力使得 Emboss 能够构建非常复杂和层次化的数据结构，同时保持代码的模块化和可维护性。

### 19. `testdata/inline_type.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test definitions for inline types.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct Foo:
  0 [+1]  enum  status:
    OK      = 0
    FAILURE = 12

  1 [+1]  enum  secondary_status:
    OK      = 12
    FAILURE = 0
```
**文件分析：**

1.  **目的**: 此文件主要测试 Emboss 中**内联类型（Inline Types）**的定义。内联类型允许在结构体字段的定义中直接定义匿名枚举或结构体，而不是先在外部定义它们，然后再引用。这对于那些只在特定结构体内部使用的简单类型非常方便，可以提高代码的局部性和可读性。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Foo`**:
    *   定义了一个名为 `Foo` 的结构体。
    *   **`0 [+1] enum status:`**:
        *   在偏移量 0 处，定义了一个 1 字节的**内联枚举**，名为 `status`。
        *   `OK = 0`
        *   `FAILURE = 12`
        *   这个枚举没有在 `Foo` 结构体外部单独定义，而是直接作为 `status` 字段的类型定义在字段声明中。
    *   **`1 [+1] enum secondary_status:`**:
        *   在偏移量 1 处，定义了另一个 1 字节的**内联枚举**，名为 `secondary_status`。
        *   `OK = 12`
        *   `FAILURE = 0`
        *   这个枚举也同样是内联定义的。

**总结：**

`inline_type.emb` 文件展示了 Emboss 中内联类型的简洁和便利。它允许开发者：
*   在字段定义中直接创建匿名枚举或结构体。
*   避免为只在特定上下文中使用的简单类型创建单独的顶级定义。

这种特性有助于减少样板代码，并使数据结构定义更加紧凑和易于理解，尤其是在处理具有少量独特子类型的复杂协议或文件格式时。

### 20. `testdata/int_sizes.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test struct for 8, 16, 32, and 64 bit Ints.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct Sizes:
  0  [+1]  Int  one_byte
  1  [+2]  Int  two_byte
  3  [+3]  Int  three_byte
  6  [+4]  Int  four_byte
  10 [+5]  Int  five_byte
  15 [+6]  Int  six_byte
  21 [+7]  Int  seven_byte
  28 [+8]  Int  eight_byte
```
**文件分析：**

1.  **目的**: 此文件主要测试 Emboss 对不同字节大小的**有符号整数（`Int` 类型）**的支持。它定义了一个结构体，其中包含从 1 字节到 8 字节（即 8 位到 64 位）的各种有符号整数。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Sizes`**:
    *   定义了一个名为 `Sizes` 的结构体，其中包含一系列不同大小的 `Int` 字段：
        *   `0 [+1] Int one_byte`: 1 字节（8 位）有符号整数。
        *   `1 [+2] Int two_byte`: 2 字节（16 位）有符号整数。
        *   `3 [+3] Int three_byte`: 3 字节（24 位）有符号整数。
        *   `6 [+4] Int four_byte`: 4 字节（32 位）有符号整数。
        *   `10 [+5] Int five_byte`: 5 字节（40 位）有符号整数。
        *   `15 [+6] Int six_byte`: 6 字节（48 位）有符号整数。
        *   `21 [+7] Int seven_byte`: 7 字节（56 位）有符号整数。
        *   `28 [+8] Int eight_byte`: 8 字节（64 位）有符号整数。

**总结：**

`int_sizes.emb` 文件验证了 Emboss 对各种常见有符号整数大小的全面支持。这对于处理二进制数据中不同位宽的整数值非常重要，例如在网络协议、文件格式或硬件寄存器中。Emboss 能够根据指定的字节大小正确地解析和生成这些有符号整数。

### 21. `testdata/large_array.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Structure used for performance testing: Emboss-mediated access vs.
-- reinterpret_cast<>-style access.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct UIntArray:
  0 [+4]    UInt        element_count (e)
  4 [+4*e]  UInt:32[e]  elements
```
**文件分析：**

1.  **目的**: 此文件定义了一个包含**大型动态数组**的结构体，主要用于**性能测试**。它旨在比较通过 Emboss 视图访问数据与直接使用 `reinterpret_cast<>` 方式访问数据之间的性能差异。这对于评估 Emboss 生成代码的运行时效率非常重要。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct UIntArray`**:
    *   定义了一个名为 `UIntArray` 的结构体。
    *   `0 [+4] UInt element_count (e)`: 在偏移量 0 处，一个 4 字节的无符号整数 `element_count`，别名为 `e`。这个字段存储了数组中元素的数量。
    *   `4 [+4*e] UInt:32[e] elements`: 在偏移量 4 处，一个 `UInt:32` 类型的数组 `elements`。
        *   `[+4*e]` 表示数组的总大小是 `element_count` 字段的值 `e` 乘以 4 字节（因为每个 `UInt:32` 元素是 4 字节）。
        *   `[e]` 表示数组的元素数量由 `element_count` 字段的值 `e` 决定。
    *   这个结构体定义了一个典型的长度前缀数组，其中数组的长度在运行时确定。

**总结：**

`large_array.emb` 文件是一个简洁而有效的性能测试用例。它通过定义一个包含动态大小的 `UInt:32` 数组的结构体，使得开发者可以比较 Emboss 生成的访问器与直接内存访问在处理大型数组时的性能。这对于确保 Emboss 在实际应用中能够提供足够的性能至关重要。

### 22. `testdata/nested_structure.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct Container:
  0  [+4]  UInt  weight
  4  [+8]  Box   important_box
  12 [+8]  Box   other_box


struct Box:
  0 [+4]  UInt  id
  4 [+4]  UInt  count


struct Truck:
  0 [+4]   UInt          id
  4 [+40]  Container[2]  cargo
```
**文件分析：**

1.  **目的**: 此文件主要测试 Emboss 中**嵌套结构体（Nested Structures）**的定义和使用。它展示了如何在一个结构体中包含另一个结构体的实例，以及如何定义包含结构体数组的结构体。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Container`**:
    *   定义了一个名为 `Container` 的结构体。
    *   `0 [+4] UInt weight`: 4 字节的无符号整数 `weight`。
    *   `4 [+8] Box important_box`: 在偏移量 4 处，一个 8 字节的 `Box` 类型字段 `important_box`。这表明 `Container` 结构体包含了一个 `Box` 结构体。
    *   `12 [+8] Box other_box`: 在偏移量 12 处，另一个 8 字节的 `Box` 类型字段 `other_box`。

4.  **`struct Box`**:
    *   定义了一个名为 `Box` 的结构体。
    *   `0 [+4] UInt id`: 4 字节的无符号整数 `id`。
    *   `4 [+4] UInt count`: 4 字节的无符号整数 `count`。
    *   `Box` 结构体的总大小是 4 + 4 = 8 字节，这与 `Container` 结构体中 `Box` 字段的大小 `[+8]` 相匹配。

5.  **`struct Truck`**:
    *   定义了一个名为 `Truck` 的结构体。
    *   `0 [+4] UInt id`: 4 字节的无符号整数 `id`。
    *   `4 [+40] Container[2] cargo`: 在偏移量 4 处，一个 40 字节的 `Container` 数组 `cargo`，包含 2 个元素。
        *   `Container` 结构体的总大小是 4 (`weight`) + 8 (`important_box`) + 8 (`other_box`) = 20 字节。
        *   因此，`Container[2]` 的总大小是 2 * 20 = 40 字节，这与 `[+40]` 相匹配。
    *   这展示了如何定义包含结构体数组的结构体，从而构建更复杂的数据层次。

**总结：**

`nested_structure.emb` 文件清晰地展示了 Emboss 对嵌套结构体的支持，包括：
*   在一个结构体中包含另一个结构体的实例。
*   定义结构体数组。

这种能力使得 Emboss 能够描述和解析具有复杂层次结构的二进制数据，这在许多实际应用中都非常常见，例如文件系统、网络协议或复杂的数据包格式。

### 23. `testdata/next_keyword.emb`

```emboss
# Copyright 2022 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test structures for the `$next` keyword.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct NextKeyword:
  0       [+4]  UInt  value32
  $next   [+2]  UInt  value16
  $next   [+1]  UInt  value8
  $next+3 [+1]  UInt  value8_offset
```
**文件分析：**

1.  **目的**: 此文件专门用于测试 Emboss 中的特殊关键字 `$next`。`$next` 关键字用于指定字段的起始偏移量紧接着前一个字段的末尾。这是一种方便的语法，用于定义连续的、紧密打包的字段，而无需手动计算每个字段的精确偏移量。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct NextKeyword`**:
    *   定义了一个名为 `NextKeyword` 的结构体。
    *   `0 [+4] UInt value32`: 在偏移量 0 处，一个 4 字节的无符号整数 `value32`。这是第一个字段，其偏移量是显式指定的。
    *   `$next [+2] UInt value16`: 在 `$next` 处，一个 2 字节的无符号整数 `value16`。
        *   `$next` 表示 `value16` 的起始偏移量紧接着 `value32` 的末尾。由于 `value32` 占用 4 字节，所以 `value16` 的起始偏移量是 4。
    *   `$next [+1] UInt value8`: 在 `$next` 处，一个 1 字节的无符号整数 `value8`。
        *   `$next` 表示 `value8` 的起始偏移量紧接着 `value16` 的末尾。由于 `value16` 占用 2 字节，所以 `value8` 的起始偏移量是 4 + 2 = 6。
    *   `$next+3 [+1] UInt value8_offset`: 在 `$next+3` 处，一个 1 字节的无符号整数 `value8_offset`。
        *   `$next+3` 表示 `value8_offset` 的起始偏移量紧接着 `value8` 的末尾，再加上 3 个字节的偏移。由于 `value8` 占用 1 字节，所以 `value8_offset` 的起始偏移量是 6 + 1 + 3 = 10。

**总结：**

`next_keyword.emb` 文件清晰地展示了 `$next` 关键字的用法，它提供了一种简洁的方式来定义连续的字段，而无需手动计算每个字段的绝对偏移量。这对于描述紧密打包的二进制数据格式非常有用，可以提高 Emboss 定义的可读性和可维护性。

### 24. `testdata/no_cpp_namespace.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test .emb to ensure that the generated type ends up in the
-- ::emboss_generated_code namespace when the [(cpp) namespace] attribute is not
-- set.


enum Foo:
  VALUE = 10
```
**文件分析：**

1.  **目的**: 此文件旨在测试 Emboss 在**没有显式设置 `[(cpp) namespace]` 属性**时，生成的 C++ 类型（这里是一个枚举）会默认放置在哪个命名空间中。根据文件注释，预期结果是它会被放置在 `::emboss_generated_code` 命名空间下。

2.  **全局属性**:
    *   **缺失 `[$default byte_order]` 和 `[(cpp) namespace]`**: 这个文件故意没有设置任何全局属性。这是测试的关键点。

3.  **`enum Foo`**:
    *   定义了一个名为 `Foo` 的枚举类型。
    *   `VALUE = 10`: 枚举中包含一个值为 10 的 `VALUE` 成员。

**总结：**

`no_cpp_namespace.emb` 文件验证了 Emboss 在没有显式指定 C++ 命名空间时的默认行为。它确认了如果开发者没有提供 `[(cpp) namespace]` 属性，Emboss 会将生成的 C++ 代码放置在 `::emboss_generated_code` 命名空间下。这对于理解 Emboss 的默认行为以及在不希望自定义命名空间时如何使用它非常重要。

### 25. `testdata/no_enum_traits.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test .emb to ensure that compilation succedes if enum traits are disabled.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]

enum Foo:
  VALUE = 10

struct Bar:
  0 [+1] Foo foo
```
**文件分析：**

1.  **目的**: 此文件旨在测试 Emboss 在**禁用枚举特性（enum traits）**时，编译是否仍然成功。枚举特性通常包括一些辅助函数或元数据，用于方便地操作枚举值（例如，将枚举值转换为字符串，或检查枚举值是否有效）。禁用这些特性可以减小生成代码的大小或避免某些依赖。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`enum Foo`**:
    *   定义了一个名为 `Foo` 的枚举类型。
    *   `VALUE = 10`: 枚举中包含一个值为 10 的 `VALUE` 成员。

4.  **`struct Bar`**:
    *   `0 [+1] Foo foo`: 定义了一个名为 `Bar` 的结构体，其中包含一个 1 字节的 `Foo` 枚举类型字段 `foo`。

**总结：**

`no_enum_traits.emb` 文件是一个简单的测试用例，用于验证 Emboss 编译器在特定配置下（即禁用枚举特性时）的正确性。虽然这个文件本身没有显式地包含禁用枚举特性的指令（这通常是通过命令行参数或构建系统配置来完成的），但它的存在表明 Emboss 提供了这种灵活性，允许开发者根据项目需求来控制生成代码的特性。

### 26. `testdata/parameters.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]

enum Product:
  VERSION_1 = 0
  VERSION_2 = 10
  VERSION_X = 23

enum MessageId:
  AXIS   = 0
  CONFIG = 1

struct MultiVersion(product: Product):
  0 [+1]     MessageId                                   message_id
  if message_id == MessageId.AXIS:
    1 [+12]  Axes(product == Product.VERSION_X ? 3 : 2)  axes

  if message_id == MessageId.CONFIG:
    1 [+4]   Config                                      config

  if product == Product.VERSION_X && message_id == MessageId.CONFIG:
    1 [+8]   ConfigVX()                                  config_vx


struct Axes(axes: UInt:4):
  0 [+axes*4]  Axis(AxisType.GENERIC)[]  values
  if axes > 0:
    0 [+4]     Axis(AxisType.X_AXIS)     x

  if axes > 1:
    4 [+4]     Axis(AxisType.Y_AXIS)     y

  if axes > 2:
    8 [+4]     Axis(AxisType.Z_AXIS)     z

  let axis_count_plus_one = axes+1


struct AxisPair(axis_type_a_parameter: AxisType, axis_type_b_parameter: AxisType):
  0 [+4]  Axis(axis_type_a)  axis_a
  4 [+4]  Axis(axis_type_b)  axis_b
  let axis_type_a = axis_type_a_parameter
  let axis_type_b = axis_type_b_parameter


struct AxesEnvelope:
  0 [+1]             UInt:8            axis_count
  1 [+axis_count*4]  Axes(axis_count)  axes


enum AxisType:
  GENERIC = -1
  X_AXIS  = 1
  Y_AXIS  = 2
  Z_AXIS  = 3


struct Axis(axis_type_parameter: AxisType):
  0 [+4]    UInt:32  value
  if axis_type == AxisType.X_AXIS:
    0 [+4]  UInt:32  x

  if axis_type == AxisType.Y_AXIS:
    0 [+4]  UInt:32  y

  if axis_type == AxisType.Z_AXIS:
    0 [+4]  UInt:32  z

  let axis_type = axis_type_parameter


bits Config():
  31 [+1]  Flag  power


struct ConfigVX:
  0  [+4]  bits:
    31 [+1]       Flag  power

  4  [+4]         UInt  gain


struct StructWithUnusedParameter(x: UInt:8):
  0 [+1]  UInt  y

# StructContainingStructWithUnusedParameter is used to ensure that a struct is
# not Ok() if it does not have its parameters, even if it does not directly use
# those parameters.


struct StructContainingStructWithUnusedParameter:
  0 [+1]  StructWithUnusedParameter(x)  swup
  1 [+1]  UInt                          x

struct BiasedValue(bias: UInt:8):
  0 [+1]  UInt  raw_value
  let value = raw_value+bias

struct VirtualFirstFieldWithParam(param: UInt:8):
  # Regression test: virtual fields did not have `public:` annotations, causing
  # them to pick up the `private:` annotation from the parameter accessor when
  # they were first in the struct.
  let value = x
  0 [+1]  UInt  x

struct ConstVirtualFirstFieldWithParam(param: UInt:8):
  # Regression test: see VirtualFirstFieldWithParam
  let value = 10
  0 [+1]  UInt  x

struct SizedArrayOfBiasedValues:
  0 [+1]   UInt                 element_count (ec)
  1 [+1]   UInt                 bias
  2 [+ec]  BiasedValue(bias)[]  values
```
**文件分析：**

1.  **目的**: 此文件全面测试了 Emboss 中**参数化结构体（Parameterized Structures）**的功能。参数化结构体允许在定义结构体时接受参数，这些参数可以在结构体内部用于定义字段的类型、大小、偏移量或条件。这使得 Emboss 能够描述更通用、可配置的数据结构。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`enum Product`** 和 **`enum MessageId`**:
    *   定义了两个枚举类型，用于在后续的参数化结构体中作为参数或条件。

4.  **`struct MultiVersion(product: Product)`**:
    *   这是一个参数化结构体，接受一个 `Product` 类型的参数 `product`。
    *   `0 [+1] MessageId message_id`: 消息 ID 字段。
    *   `if message_id == MessageId.AXIS: 1 [+12] Axes(product == Product.VERSION_X ? 3 : 2) axes`: 如果 `message_id` 是 `AXIS`，则包含一个 `Axes` 结构体。`Axes` 结构体的参数是根据 `product` 的值动态确定的（如果 `product` 是 `VERSION_X` 则为 3，否则为 2）。
    *   `if message_id == MessageId.CONFIG: 1 [+4] Config config`: 如果 `message_id` 是 `CONFIG`，则包含一个 `Config` 结构体。
    *   `if product == Product.VERSION_X && message_id == MessageId.CONFIG: 1 [+8] ConfigVX() config_vx`: 如果 `product` 是 `VERSION_X` 且 `message_id` 是 `CONFIG`，则包含一个 `ConfigVX` 结构体。
    *   这个结构体展示了如何根据参数和字段值来动态地选择包含不同的子结构体。

5.  **`struct Axes(axes: UInt:4)`**:
    *   接受一个 4 位的无符号整数参数 `axes`。
    *   `0 [+axes*4] Axis(AxisType.GENERIC)[] values`: 一个 `Axis` 数组，其总大小由 `axes*4` 决定，每个 `Axis` 元素的参数是 `AxisType.GENERIC`。
    *   `if axes > 0: 0 [+4] Axis(AxisType.X_AXIS) x`: 如果 `axes` 大于 0，则包含一个 `X_AXIS` 类型的 `Axis` 字段。
    *   `if axes > 1: 4 [+4] Axis(AxisType.Y_AXIS) y`: 如果 `axes` 大于 1，则包含一个 `Y_AXIS` 类型的 `Axis` 字段。
    *   `if axes > 2: 8 [+4] Axis(AxisType.Z_AXIS) z`: 如果 `axes` 大于 2，则包含一个 `Z_AXIS` 类型的 `Axis` 字段。
    *   `let axis_count_plus_one = axes+1`: 定义一个计算字段，其值依赖于参数 `axes`。
    *   这个结构体展示了如何使用参数来控制数组的大小和条件字段的包含。

6.  **`struct AxisPair(axis_type_a_parameter: AxisType, axis_type_b_parameter: AxisType)`**:
    *   接受两个 `AxisType` 类型的参数。
    *   `0 [+4] Axis(axis_type_a) axis_a`: 包含一个 `Axis` 字段，其参数是 `axis_type_a`。
    *   `4 [+4] Axis(axis_type_b) axis_b`: 包含另一个 `Axis` 字段，其参数是 `axis_type_b`。
    *   `let axis_type_a = axis_type_a_parameter` 和 `let axis_type_b = axis_type_b_parameter`: 将参数赋值给 `let` 字段，以便在结构体内部使用。
    *   这个结构体展示了如何将参数传递给嵌套结构体。

7.  **`struct AxesEnvelope`**:
    *   `0 [+1] UInt:8 axis_count`: 轴的数量。
    *   `1 [+axis_count*4] Axes(axis_count) axes`: 一个 `Axes` 结构体，其参数是 `axis_count` 字段的值。这展示了如何将一个字段的值作为参数传递给另一个结构体。

8.  **`enum AxisType`**:
    *   定义了轴类型枚举。

9.  **`struct Axis(axis_type_parameter: AxisType)`**:
    *   接受一个 `AxisType` 类型的参数 `axis_type_parameter`。
    *   `0 [+4] UInt:32 value`: 轴的值。
    *   `if axis_type == AxisType.X_AXIS: 0 [+4] UInt:32 x`: 如果 `axis_type` 是 `X_AXIS`，则将 `value` 字段别名为 `x`。
    *   `let axis_type = axis_type_parameter`: 将参数赋值给 `let` 字段。
    *   这个结构体展示了如何使用参数来控制字段的别名。

10. **`bits Config()`**:
    *   一个简单的位域，没有参数。

11. **`struct ConfigVX`**:
    *   一个简单的结构体。

12. **`struct StructWithUnusedParameter(x: UInt:8)`**:
    *   接受一个参数 `x`，但结构体内部没有直接使用它。这用于测试 Emboss 如何处理未使用的参数。

13. **`struct StructContainingStructWithUnusedParameter`**:
    *   `0 [+1] StructWithUnusedParameter(x) swup`: 包含一个 `StructWithUnusedParameter` 结构体，并将其参数设置为 `x`。
    *   `1 [+1] UInt x`: `x` 字段。
    *   这个结构体用于确保即使参数没有被直接使用，如果它没有被提供，结构体也会被认为是无效的。

14. **`struct BiasedValue(bias: UInt:8)`**:
    *   接受一个参数 `bias`。
    *   `0 [+1] UInt raw_value`: 原始值。
    *   `let value = raw_value+bias`: 定义一个计算字段 `value`，其值是 `raw_value` 加上 `bias`。这展示了参数在计算字段中的使用。

15. **`struct VirtualFirstFieldWithParam(param: UInt:8)`** 和 **`struct ConstVirtualFirstFieldWithParam(param: UInt:8)`**:
    *   这些结构体用于回归测试，确保虚拟字段在有参数的情况下也能正确生成。

16. **`struct SizedArrayOfBiasedValues`**:
    *   `0 [+1] UInt element_count (ec)`: 元素数量。
    *   `1 [+1] UInt bias`: 偏置值。
    *   `2 [+ec] BiasedValue(bias)[] values`: 一个 `BiasedValue` 数组，其元素数量由 `ec` 决定，每个 `BiasedValue` 元素的参数是 `bias` 字段的值。这展示了如何将字段的值作为参数传递给数组中的每个元素。

**总结：**

`parameters.emb` 文件全面展示了 Emboss 参数化结构体的强大功能和灵活性。它涵盖了：
*   将参数用于控制字段的类型、大小、偏移量和条件。
*   将字段的值作为参数传递给嵌套结构体或数组元素。
*   参数在计算字段中的使用。
*   对未使用的参数和前向引用的处理。

这些特性使得 Emboss 能够描述高度通用和可配置的二进制数据格式，从而大大提高了 Emboss 定义的重用性和适应性。

### 27. `testdata/requires.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct RequiresIntegers:
  [requires: zero_through_nine <= ten_through_twenty - 10]

  0 [+1]  UInt  zero_through_nine   [requires: 0 <= this <= 9]

  1 [+1]  Int   ten_through_twenty  [requires: 10 <= this <= 20]

  2 [+1]  UInt  disjoint
    [requires: 0 <= this <= 5 || 15 <= this <= 20]

  let ztn_plus_ttt = zero_through_nine + ten_through_twenty
    [requires: 10 <= this <= 19]

  let alias_of_zero_through_nine = zero_through_nine
    [requires: 2 <= this <= 7]

  let zero_through_nine_plus_five = zero_through_nine + 5
    [requires: 5 <= this <= 10]


struct RequiresBools:
  [requires: a || b]

  0 [+1]  bits:
    0 [+1]  Flag  a
    1 [+1]  Flag  b
    2 [+1]  Flag  must_be_true
      [requires: this]
    3 [+1]  Flag  must_be_false
      [requires: this == false]

  let b_must_be_false = b == false
    [requires: this]

  let alias_of_a_must_be_true = a
    [requires: this]


struct RequiresEnums:
  [requires: a == Enum.EN0 || b == Enum.EN0]

  enum Enum:
    EN0 = 0
    EN1 = 1
    EN2 = 2
    EN3 = 3

  0 [+1]  Enum  a
  1 [+1]  Enum  b
  2 [+1]  Enum  c
    [requires: this == Enum.EN0 || this == Enum.EN1]

  let filtered_a = a == Enum.EN0 ? Enum.EN1 : a
    [requires: this == Enum.EN1]

  let alias_of_a = a
    [requires: this == Enum.EN1]


struct RequiresWithOptionalFields:
  [requires: a || b]
  0 [+1]  bits:
    0 [+1]  Flag  a
    1 [+1]  Flag  b_exists
    if b_exists:
      2 [+1]  Flag b
    if b_exists:
      2 [+1]  Flag b_true
        [requires: this]


struct RequiresInArrayElements:
  struct Element:
    0 [+1]  UInt:8  x  [requires: 0 <= this <= 10]

  0 [+4]  Element[]  xs
```
**文件分析：**

1.  **目的**: 此文件全面测试了 Emboss 中的 `[requires: expression]` 属性。`requires` 属性用于定义字段或结构体的**约束条件**。如果数据不满足这些条件，那么相应的字段或整个结构体将被视为无效。这对于数据验证和确保数据符合预期格式非常有用。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct RequiresIntegers`**:
    *   **结构体级别 `requires`**: `[requires: zero_through_nine <= ten_through_twenty - 10]`
        *   这个约束条件应用于整个 `RequiresIntegers` 结构体。它要求 `zero_through_nine` 的值必须小于或等于 `ten_through_twenty - 10`。
    *   **字段级别 `requires`**:
        *   `0 [+1] UInt zero_through_nine [requires: 0 <= this <= 9]`: `zero_through_nine` 字段的值必须在 0 到 9 之间。`this` 关键字在这里指代当前字段的值。
        *   `1 [+1] Int ten_through_twenty [requires: 10 <= this <= 20]`: `ten_through_twenty` 字段的值必须在 10 到 20 之间。
        *   `2 [+1] UInt disjoint [requires: 0 <= this <= 5 || 15 <= this <= 20]`: `disjoint` 字段的值必须在 0 到 5 之间，或者在 15 到 20 之间。这展示了 `||` (OR) 运算符在 `requires` 中的使用。
    *   **`let` 字段 `requires`**:
        *   `let ztn_plus_ttt = zero_through_nine + ten_through_twenty [requires: 10 <= this <= 19]`: 计算字段 `ztn_plus_ttt` 的值必须在 10 到 19 之间。
        *   `let alias_of_zero_through_nine = zero_through_nine [requires: 2 <= this <= 7]`: 别名字段 `alias_of_zero_through_nine` 的值必须在 2 到 7 之间。
        *   `let zero_through_nine_plus_five = zero_through_nine + 5 [requires: 5 <= this <= 10]`: 计算字段 `zero_through_nine_plus_five` 的值必须在 5 到 10 之间。
    *   这个结构体展示了 `requires` 属性可以应用于结构体本身、普通字段和 `let` 字段，并且支持各种数值比较和逻辑运算符。

4.  **`struct RequiresBools`**:
    *   **结构体级别 `requires`**: `[requires: a || b]`
        *   要求 `a` 或 `b` 至少有一个为真。
    *   **字段级别 `requires`**:
        *   `0 [+1] Flag a`
        *   `1 [+1] Flag b`
        *   `2 [+1] Flag must_be_true [requires: this]`: `must_be_true` 字段的值必须为真。
        *   `3 [+1] Flag must_be_false [requires: this == false]`: `must_be_false` 字段的值必须为假。
    *   **`let` 字段 `requires`**:
        *   `let b_must_be_false = b == false [requires: this]`: `b_must_be_false` 的值必须为真（即 `b` 必须为假）。
        *   `let alias_of_a_must_be_true = a [requires: this]`: `alias_of_a_must_be_true` 的值必须为真（即 `a` 必须为真）。
    *   这个结构体展示了 `requires` 属性在布尔类型字段和 `Flag` 类型字段上的应用。

5.  **`struct RequiresEnums`**:
    *   **结构体级别 `requires`**: `[requires: a == Enum.EN0 || b == Enum.EN0]`
        *   要求 `a` 或 `b` 至少有一个等于 `Enum.EN0`。
    *   **枚举定义**: 定义了一个内部枚举 `Enum`。
    *   **字段级别 `requires`**:
        *   `0 [+1] Enum a`
        *   `1 [+1] Enum b`
        *   `2 [+1] Enum c [requires: this == Enum.EN0 || this == Enum.EN1]`: `c` 字段的值必须是 `Enum.EN0` 或 `Enum.EN1`。
    *   **`let` 字段 `requires`**:
        *   `let filtered_a = a == Enum.EN0 ? Enum.EN1 : a [requires: this == Enum.EN1]`: `filtered_a` 的值必须是 `Enum.EN1`。
        *   `let alias_of_a = a [requires: this == Enum.EN1]`: `alias_of_a` 的值必须是 `Enum.EN1`。
    *   这个结构体展示了 `requires` 属性在枚举类型字段上的应用，包括枚举值的比较。

6.  **`struct RequiresWithOptionalFields`**:
    *   **结构体级别 `requires`**: `[requires: a || b]`
        *   要求 `a` 或 `b` 至少有一个为真。
    *   **条件字段**:
        *   `0 [+1] Flag a`
        *   `1 [+1] Flag b_exists`
        *   `if b_exists: 2 [+1] Flag b`: 如果 `b_exists` 为真，则包含 `b` 字段。
        *   `if b_exists: 2 [+1] Flag b_true [requires: this]`: 如果 `b_exists` 为真，则包含 `b_true` 字段，并且 `b_true` 必须为真。
    *   这个结构体展示了 `requires` 属性与条件字段的结合使用。

7.  **`struct RequiresInArrayElements`**:
    *   **内部结构体 `Element`**:
        *   `0 [+1] UInt:8 x [requires: 0 <= this <= 10]`: `Element` 结构体中的 `x` 字段的值必须在 0 到 10 之间。
    *   **数组字段**:
        *   `0 [+4] Element[] xs`: 一个 `Element` 结构体数组。
    *   这个结构体展示了 `requires` 属性可以应用于数组的每个元素。

**总结：**

`requires.emb` 文件全面展示了 Emboss 中 `[requires: expression]` 属性的强大功能和灵活性。它允许开发者：
*   在结构体、字段和 `let` 字段上定义各种约束条件。
*   使用数值、布尔和枚举类型的比较。
*   结合逻辑运算符 (`&&`, `||`) 和三元运算符。
*   将 `requires` 属性应用于条件字段和数组元素。

这些特性使得 Emboss 能够非常精确地定义数据格式的有效性规则，从而在解析和生成二进制数据时提供强大的数据验证能力。

### 28. `testdata/start_size_range.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct StartSize:
  0   [+1]  UInt       size (s)
  1   [+2]  UInt       start_size_constants
  3   [+s]  UInt:8[s]  payload
  3+s [+4]  UInt       counter
```
**文件分析：**

1.  **目的**: 此文件主要测试 Emboss 中**动态大小字段的起始偏移量和大小范围**。它展示了一个常见的模式：一个字段定义了后续数据块的长度，然后一个动态大小的数组使用这个长度，最后另一个字段紧接着动态数组之后。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct StartSize`**:
    *   定义了一个名为 `StartSize` 的结构体。
    *   `0 [+1] UInt size (s)`: 在偏移量 0 处，一个 1 字节的无符号整数 `size`，别名为 `s`。这个字段将用于指定 `payload` 数组的长度。
    *   `1 [+2] UInt start_size_constants`: 在偏移量 1 处，一个 2 字节的无符号整数 `start_size_constants`。这个字段似乎是一个占位符，或者用于测试固定大小字段与动态大小字段的混合。
    *   `3 [+s] UInt:8[s] payload`: 在偏移量 3 处，一个 `UInt:8` 类型的数组 `payload`。
        *   `[+s]` 表示数组的总大小由 `size` 字段的值 `s` 决定。
        *   `[s]` 表示数组的元素数量由 `size` 字段的值 `s` 决定。
    *   `3+s [+4] UInt counter`: 在偏移量 `3+s` 处，一个 4 字节的无符号整数 `counter`。
        *   `3+s` 表示 `counter` 字段的起始偏移量紧接着 `payload` 数组的末尾。

**总结：**

`start_size_range.emb` 文件清晰地展示了 Emboss 如何处理动态大小字段的起始偏移量和大小范围。它演示了：
*   一个字段的值如何控制另一个字段的长度。
*   如何定义一个字段紧接着动态大小字段之后。

这种能力在处理各种协议和文件格式时非常常见，因为它们通常包含长度前缀的数据块。

### 29. `testdata/subtypes.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test cases for types containing types.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct Out:
  struct In:
    struct InIn:
      enum InInIn:
        NO           = 0
        YES          = 1

      let outer_offset = 24

      0 [+1]  InInIn  field_enum
      # In2 should be Out.In2, despite In2 appearing in an enclosing scope and
      # later in the source file.

      1 [+1]  In2     in_2

    0              [+2]  InIn         in_in_1

    2              [+2]  InIn         in_in_2

    4              [+1]  InIn.InInIn  in_in_in_1

    5              [+1]  In2          in_2

    6              [+1]  UInt         name_collision
    # name_collision should resolve to Out.In.name_collision, not
    # Out.name_collision, and there should be no error about ambiguous
    # resolution.  (Note that since field references are actually used at
    # runtime, and there isn't necessarily any enclosing Out object for an
    # Out.In at runtime, it does not make sense for a field name to resolve to
    # a field in an outer struct.)
    # TODO(bolms): Add a warning for this case, since it is somewhat subtle.

    name_collision [+1]  UInt         name_collision_check

  struct In2:
    0 [+1]  UInt  field_byte

  0                    [+8]  In              in_1
  8                    [+8]  In              in_2
  16                   [+2]  In.InIn         in_in_1
  18                   [+2]  In.InIn         in_in_2
  20                   [+1]  In.InIn.InInIn  in_in_in_1
  21                   [+1]  In.InIn.InInIn  in_in_in_2
  22                   [+2]  UInt            name_collision
  In.InIn.outer_offset [+1]  UInt            nested_constant_check
```
**文件分析：**

1.  **目的**: 此文件是 Emboss 中**类型嵌套（Types Containing Types）**的复杂测试用例。它展示了如何在结构体内部定义其他结构体和枚举，以及如何处理命名冲突和作用域解析。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Out`**:
    *   定义了一个名为 `Out` 的顶级结构体。

    *   **`struct In` (嵌套在 `Out` 中)**:
        *   定义了一个名为 `In` 的结构体，嵌套在 `Out` 结构体内部。

        *   **`struct InIn` (嵌套在 `In` 中)**:
            *   定义了一个名为 `InIn` 的结构体，嵌套在 `In` 结构体内部。

            *   **`enum InInIn` (嵌套在 `InIn` 中)**:
                *   定义了一个名为 `InInIn` 的枚举，嵌套在 `InIn` 结构体内部。
                *   `NO = 0`
                *   `YES = 1`

            *   `let outer_offset = 24`: 定义了一个 `let` 字段 `outer_offset`。
            *   `0 [+1] InInIn field_enum`: 包含一个 `InInIn` 枚举类型的字段。
            *   `1 [+1] In2 in_2`: 包含一个 `In2` 类型的字段。注释指出 `In2` 应该解析为 `Out.In2`，即使它在 `In` 结构体内部被引用，并且 `In2` 在 `Out` 结构体中定义在 `In` 之后。这测试了 Emboss 的作用域解析规则。

        *   `0 [+2] InIn in_in_1`: 包含一个 `InIn` 结构体。
        *   `2 [+2] InIn in_in_2`: 包含另一个 `InIn` 结构体。
        *   `4 [+1] InIn.InInIn in_in_in_1`: 包含一个 `InIn.InInIn` 枚举类型的字段。这展示了如何通过完整的路径引用嵌套类型。
        *   `5 [+1] In2 in_2`: 包含一个 `In2` 结构体。
        *   `6 [+1] UInt name_collision`: 包含一个名为 `name_collision` 的 `UInt` 字段。
        *   `name_collision [+1] UInt name_collision_check`: 包含一个名为 `name_collision_check` 的 `UInt` 字段，其偏移量依赖于 `name_collision` 字段的值。注释强调 `name_collision` 应该解析为 `Out.In.name_collision`，而不是 `Out.name_collision`，并且不应该有歧义解析错误。这进一步测试了 Emboss 的命名解析规则。

    *   **`struct In2` (嵌套在 `Out` 中)**:
        *   定义了一个名为 `In2` 的结构体，嵌套在 `Out` 结构体内部。
        *   `0 [+1] UInt field_byte`: 包含一个 `UInt` 字段。

    *   **`Out` 结构体中的字段**:
        *   `0 [+8] In in_1`: 包含一个 `In` 结构体。
        *   `8 [+8] In in_2`: 包含另一个 `In` 结构体。
        *   `16 [+2] In.InIn in_in_1`: 包含一个 `In.InIn` 结构体。
        *   `18 [+2] In.InIn in_in_2`: 包含另一个 `In.InIn` 结构体。
        *   `20 [+1] In.InIn.InInIn in_in_in_1`: 包含一个 `In.InIn.InInIn` 枚举类型的字段。
        *   `21 [+1] In.InIn.InInIn in_in_in_2`: 包含另一个 `In.InIn.InInIn` 枚举类型的字段。
        *   `22 [+2] UInt name_collision`: 包含一个名为 `name_collision` 的 `UInt` 字段。
        *   `In.InIn.outer_offset [+1] UInt nested_constant_check`: 包含一个 `UInt` 字段，其偏移量依赖于 `In.InIn` 结构体中的 `outer_offset` 常量。这展示了如何引用嵌套结构体中的 `let` 字段。

**总结：**

`subtypes.emb` 文件是一个非常复杂的 Emboss 定义，它旨在全面测试 Emboss 对类型嵌套、作用域解析和命名冲突的处理。它展示了：
*   多层嵌套的结构体和枚举。
*   在不同作用域中引用嵌套类型。
*   处理命名冲突的规则。
*   引用嵌套结构体中的 `let` 字段。

这个文件对于确保 Emboss 编译器能够正确地解析和生成具有复杂层次结构和命名规则的二进制数据非常重要。

### 30. `testdata/text_format.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Structures used specifically to test text format input and output.

[(cpp) namespace: "emboss::test"]


struct Vanilla:
  0 [+1]  UInt  a
  1 [+1]  UInt  b


struct StructWithSkippedFields:
  0 [+1]  UInt  a
  1 [+1]  UInt  b
    [text_output: "Skip"]
  2 [+1]  UInt  c


struct StructWithSkippedStructureFields:
  0 [+2]  Vanilla  a
  2 [+2]  Vanilla  b
    [text_output: "Skip"]
  4 [+2]  Vanilla  c
```
**文件分析：**

1.  **目的**: 此文件专门用于测试 Emboss 的**文本格式输入和输出**功能。它展示了如何控制在生成文本表示时，哪些字段应该被包含或跳过。这对于调试、日志记录或与人类可读格式进行交互非常有用。

2.  **全局属性**:
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Vanilla`**:
    *   定义了一个名为 `Vanilla` 的简单结构体，包含两个 1 字节的无符号整数 `a` 和 `b`。
    *   这个结构体将作为基准，其所有字段都应该在文本输出中显示。

4.  **`struct StructWithSkippedFields`**:
    *   `0 [+1] UInt a`: 字段 `a`。
    *   `1 [+1] UInt b [text_output: "Skip"]`: 字段 `b`。
        *   `[text_output: "Skip"]`: **这是此文件的关键点。** 这个属性指示 Emboss 在生成文本输出时，应该跳过 `b` 字段。
    *   `2 [+1] UInt c`: 字段 `c`。
    *   这个结构体测试了如何跳过单个基本类型字段的文本输出。

5.  **`struct StructWithSkippedStructureFields`**:
    *   `0 [+2] Vanilla a`: 结构体字段 `a`。
    *   `2 [+2] Vanilla b [text_output: "Skip"]`: 结构体字段 `b`。
        *   `[text_output: "Skip"]`: 这个属性指示 Emboss 在生成文本输出时，应该跳过整个 `b` 结构体字段。
    *   `4 [+2] Vanilla c`: 结构体字段 `c`。
    *   这个结构体测试了如何跳过整个嵌套结构体字段的文本输出。

**总结：**

`text_format.emb` 文件展示了 Emboss 如何通过 `[text_output: "Skip"]` 属性来控制生成文本格式时的字段可见性。这对于：
*   **调试**: 隐藏不重要的字段，只关注关键数据。
*   **日志记录**: 生成更简洁、更具可读性的日志。
*   **用户界面**: 为用户提供更精简的数据视图。

这种能力使得 Emboss 在处理二进制数据时，不仅能够进行高效的二进制解析和生成，还能够提供灵活的文本表示，从而满足不同的应用需求。

### 31. `testdata/uint_sizes.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Test structs for 8, 16, 32, and 64 bit UInts and enums.

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct Sizes:
  0  [+1]  UInt  one_byte
  1  [+2]  UInt  two_byte
  3  [+3]  UInt  three_byte
  6  [+4]  UInt  four_byte
  10 [+5]  UInt  five_byte
  15 [+6]  UInt  six_byte
  21 [+7]  UInt  seven_byte
  28 [+8]  UInt  eight_byte


struct BigEndianSizes:
  [$default byte_order: "BigEndian"]
  0  [+1]  UInt  one_byte
  1  [+2]  UInt  two_byte
  3  [+3]  UInt  three_byte
  6  [+4]  UInt  four_byte
  10 [+5]  UInt  five_byte
  15 [+6]  UInt  six_byte
  21 [+7]  UInt  seven_byte
  28 [+8]  UInt  eight_byte


struct AlternatingEndianSizes:
  [$default byte_order: "BigEndian"]
  0  [+1]  UInt  one_byte    [byte_order: "BigEndian"]
  1  [+2]  UInt  two_byte    [byte_order: "LittleEndian"]
  3  [+3]  UInt  three_byte                                # default to "BigEndian"
  6  [+4]  UInt  four_byte   [byte_order: "LittleEndian"]
  10 [+5]  UInt  five_byte                                 # default to "BigEndian"
  15 [+6]  UInt  six_byte    [byte_order: "LittleEndian"]
  21 [+7]  UInt  seven_byte  [byte_order: "BigEndian"]
  28 [+8]  UInt  eight_byte  [byte_order: "LittleEndian"]


struct EnumSizes:
  0  [+1]  Enum  one_byte
  1  [+2]  Enum  two_byte
  3  [+3]  Enum  three_byte
  6  [+4]  Enum  four_byte
  10 [+5]  Enum  five_byte
  15 [+6]  Enum  six_byte
  21 [+7]  Enum  seven_byte
  28 [+8]  Enum  eight_byte


struct ExplicitlySizedEnumSizes:
  0  [+1]    ExplicitlySizedEnum  one_byte
  1  [+2]    ExplicitlySizedEnum  two_byte
  3  [+3]    ExplicitlySizedEnum  three_byte
  6  [+4]    bits:
    0 [+28]  ExplicitlySizedEnum  three_and_a_half_byte


enum Enum:
  VALUE1        = 1
  VALUE10       = 10
  VALUE100      = 100
  VALUE1000     = 1000
  VALUE10000    = 10000
  VALUE100000   = 100000
  VALUE1000000  = 1000000
  VALUE10000000 = 10000000


enum ExplicitlySizedEnum:
  [maximum_bits: 28]
  VALUE1        = 1
  VALUE10       = 10
  VALUE100      = 100
  VALUE1000     = 1000
  VALUE10000    = 10000
  VALUE100000   = 100000
  VALUE1000000  = 1000000
  VALUE10000000 = 10000000


struct ArraySizes:
  0  [+2]   UInt:8[2]   one_byte
  2  [+4]   UInt:16[2]  two_byte
  6  [+6]   UInt:24[2]  three_byte
  12 [+8]   UInt:32[2]  four_byte
  20 [+10]  UInt:40[2]  five_byte
  30 [+12]  UInt:48[2]  six_byte
  42 [+14]  UInt:56[2]  seven_byte
  56 [+16]  UInt:64[2]  eight_byte
```
**文件分析：**

1.  **目的**: 此文件全面测试了 Emboss 对不同字节大小的**无符号整数（`UInt` 类型）**和枚举的支持，以及在不同字节序下的行为。它还测试了具有显式位宽的数组。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct Sizes`**:
    *   定义了一个名为 `Sizes` 的结构体，其中包含一系列不同大小的 `UInt` 字段，从 1 字节到 8 字节。
    *   `0 [+1] UInt one_byte`: 1 字节（8 位）无符号整数。
    *   ...
    *   `28 [+8] UInt eight_byte`: 8 字节（64 位）无符号整数。
    *   这个结构体测试了在默认小端序下，Emboss 对各种大小无符号整数的支持。

4.  **`struct BigEndianSizes`**:
    *   `[$default byte_order: "BigEndian"]`: 在这个结构体内部，将默认字节序覆盖为大端序。
    *   它包含了与 `Sizes` 结构体相同的字段，但这些字段将使用大端序进行编码和解码。
    *   这个结构体测试了在大端序下，Emboss 对各种大小无符号整数的支持。

5.  **`struct AlternatingEndianSizes`**:
    *   `[$default byte_order: "BigEndian"]`: 结构体默认字节序为大端序。
    *   `0 [+1] UInt one_byte [byte_order: "BigEndian"]`: 显式指定为大端序。
    *   `1 [+2] UInt two_byte [byte_order: "LittleEndian"]`: 显式指定为小端序。
    *   `3 [+3] UInt three_byte`: 没有显式指定字节序，因此继承结构体的默认字节序（大端序）。
    *   ...
    *   这个结构体测试了在结构体级别设置默认字节序，并在字段级别进行覆盖的能力。

6.  **`struct EnumSizes`**:
    *   定义了一个名为 `EnumSizes` 的结构体，其中包含一系列不同大小的 `Enum` 字段，从 1 字节到 8 字节。
    *   `0 [+1] Enum one_byte`: 1 字节的 `Enum`。
    *   ...
    *   `28 [+8] Enum eight_byte`: 8 字节的 `Enum`。
    *   这个结构体测试了 Emboss 对各种大小枚举的支持。

7.  **`struct ExplicitlySizedEnumSizes`**:
    *   `0 [+1] ExplicitlySizedEnum one_byte`: 1 字节的 `ExplicitlySizedEnum`。
    *   `1 [+2] ExplicitlySizedEnum two_byte`: 2 字节的 `ExplicitlySizedEnum`。
    *   `3 [+3] ExplicitlySizedEnum three_byte`: 3 字节的 `ExplicitlySizedEnum`。
    *   `6 [+4] bits: 0 [+28] ExplicitlySizedEnum three_and_a_half_byte`: 在一个 4 字节的位域中，定义了一个 28 位的 `ExplicitlySizedEnum`。
    *   这个结构体测试了具有显式位宽的枚举，以及在位域中使用它们。

8.  **`enum Enum`**:
    *   定义了一个名为 `Enum` 的枚举，包含一系列不同大小的枚举值。

9.  **`enum ExplicitlySizedEnum`**:
    *   `[maximum_bits: 28]`: 显式指定枚举的最大位宽为 28 位。

10. **`struct ArraySizes`**:
    *   定义了一个名为 `ArraySizes` 的结构体，其中包含一系列具有显式位宽的 `UInt` 数组。
    *   `0 [+2] UInt:8[2] one_byte`: 2 字节的 `UInt:8` 数组，包含 2 个元素，每个元素 8 位。
    *   `2 [+4] UInt:16[2] two_byte`: 4 字节的 `UInt:16` 数组，包含 2 个元素，每个元素 16 位。
    *   ...
    *   `56 [+16] UInt:64[2] eight_byte`: 16 字节的 `UInt:64` 数组，包含 2 个元素，每个元素 64 位。
    *   这个结构体测试了 Emboss 对各种大小的无符号整数数组的支持，并显式指定了每个元素的位宽。

**总结：**

`uint_sizes.emb` 文件全面展示了 Emboss 对无符号整数和枚举的强大支持，包括：
*   各种字节大小的无符号整数。
*   在不同字节序下的行为。
*   在结构体级别和字段级别设置和覆盖字节序。
*   各种字节大小的枚举。
*   具有显式位宽的枚举。
*   具有显式位宽的无符号整数数组。

这些特性使得 Emboss 能够精确地描述和操作各种二进制数据格式中常见的无符号整数和枚举值，从而提高代码的可读性和可维护性。

### 32. `testdata/virtual_field.emb`

```emboss
# Copyright 2019 Google LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

-- Tests for virtual fields:
--
-- *   `let` constructs
-- *   TODO(bolms@): `transform` annotations
-- *   TODO(bolms@): `read` and `write` annotations

[$default byte_order: "LittleEndian"]
[(cpp) namespace: "emboss::test"]


struct StructureWithConstants:
  let ten = 10
  let twenty = 20
  let four_billion = 4_000_000_000
  let ten_billion = 10_000_000_000
  let minus_ten_billion = -10_000_000_000
  0 [+4]  UInt  value
  let alias_of_value = value
  let alias_of_alias_of_value = alias_of_value
  let alias_of_ten = ten
  let alias_of_alias_of_ten = alias_of_ten


struct StructureWithComputedValues:
  0 [+4]  UInt  value
  let doubled  = value * 2
  let plus_ten = value + 10
  let signed_doubled  = value2 * 2
  let signed_plus_ten = value2 + 10
  let product = value * value2
  4 [+4]  Int  value2


struct StructureWithConditionalValue:
  0 [+4]  UInt  x
  if x < 0x8000_0000:
    let two_x = x * 2
  let x_plus_one = x + 1


struct StructureWithValueInCondition:
  let two_x = x * 2
  0 [+4]    UInt  x
  if two_x < 100:
    4 [+4]  UInt  if_two_x_lt_100


struct StructureWithValuesInLocation:
  let two_x = x * 2
  0     [+4]      UInt     x
  two_x [+4]      UInt     offset_two_x
  4     [+two_x]  UInt:32  size_two_x


struct StructureWithBoolValue:
  let x_is_ten = x == 10
  0 [+4]  UInt  x


struct StructureWithEnumValue:
  enum Category:
    SMALL = 1
    LARGE = 2
  let x_size = x < 100 ? Category.SMALL : Category.LARGE
  0 [+4]  UInt  x


struct StructureWithBitsWithValue:
  0 [+4]  BitsWithValue  b
  let alias_of_b_sum = b.sum
  let alias_of_b_a = b.a


bits BitsWithValue:
  0  [+16]  UInt  a
  16 [+16]  UInt  b
  let sum = a + b


struct StructureUsingForeignConstants:
  StructureWithConstants.ten [+4]  UInt  x
  let one_hundred = StructureWithConstants.twenty * 5


struct SubfieldOfAlias:
  0 [+4]    struct  header:
    0 [+2]  UInt    size
    2 [+2]  UInt    message_id
  let h = header
  let size = h.size


struct RestrictedAlias:
  0 [+4]  BitsWithValue  a_b
  4 [+1]  UInt  alias_switch
  if alias_switch > 10:
    let a_b_alias = a_b


struct HasField:
  0 [+1]  UInt  z
  if $present(x.y):
    let y = x.y
  if z > 10:
    1 [+2]  struct  x:
      0 [+1]  UInt  v
      if v > 10:
        1 [+1]  UInt  y
  if $present(x):
    let x_has_y = $present(x.y)


struct VirtualUnconditionallyUsesConditional:
  0 [+1]  UInt  x
  if x == 0:
    1 [+1]  UInt  xc

  let x_nor_xc = x == 0 && xc == 0


struct UsesSize:
  0 [+1]  bits  r:
    0 [+8]  UInt  q
    let q_plus_bit_size = q + $size_in_bits
  let r_q_plus_byte_size = r.q + $size_in_bytes


struct UsesExternalSize:
  0                [+4]                                      StructureWithConstants  x
  x.$size_in_bytes [+StructureWithConstants.$size_in_bytes]  StructureWithConstants  y


struct ImplicitWriteBack:
  0 [+1]  UInt  x
  let x_plus_ten = x + 10
  let ten_plus_x = 10 + x
  let x_minus_ten = x - 10
  let ten_minus_x = 10 - x
  let ten_minus_x_plus_ten = (10 - x) + 10
```
**文件分析：**

1.  **目的**: 此文件全面测试了 Emboss 中的**虚拟字段（Virtual Fields）**。虚拟字段不是直接存储在二进制数据中的字段，而是通过 `let` 关键字定义，其值由其他字段或常量计算得出。它们提供了在 Emboss 定义中进行数据转换、计算和逻辑操作的能力，而无需修改底层二进制布局。

2.  **全局属性**:
    *   `[$default byte_order: "LittleEndian"]`: 设置默认的字节序为小端序。
    *   `[(cpp) namespace: "emboss::test"]`: 指定生成的 C++ 代码将位于 `emboss::test` 命名空间下。

3.  **`struct StructureWithConstants`**:
    *   `let ten = 10`: 定义了一个名为 `ten` 的常量虚拟字段。
    *   `let twenty = 20`: 定义了一个名为 `twenty` 的常量虚拟字段。
    *   `let four_billion = 4_000_000_000`: 定义了一个大整数常量。
    *   `let ten_billion = 10_000_000_000`: 定义了一个更大的整数常量。
    *   `let minus_ten_billion = -10_000_000_000`: 定义了一个负数常量。
    *   `0 [+4] UInt value`: 一个实际存储的字段。
    *   `let alias_of_value = value`: 定义了一个 `value` 字段的别名。
    *   `let alias_of_alias_of_value = alias_of_value`: 定义了一个别名的别名。
    *   `let alias_of_ten = ten`: 定义了一个常量虚拟字段的别名。
    *   `let alias_of_alias_of_ten = alias_of_ten`: 定义了一个常量虚拟字段别名的别名。
    *   这个结构体展示了如何定义各种类型的常量虚拟字段和别名。

4.  **`struct StructureWithComputedValues`**:
    *   `0 [+4] UInt value`: 一个无符号整数。
    *   `let doubled = value * 2`: 计算字段 `doubled`，其值是 `value` 的两倍。
    *   `let plus_ten = value + 10`: 计算字段 `plus_ten`，其值是 `value` 加 10。
    *   `4 [+4] Int value2`: 一个有符号整数。
    *   `let signed_doubled = value2 * 2`: 计算字段 `signed_doubled`，其值是 `value2` 的两倍。
    *   `let signed_plus_ten = value2 + 10`: 计算字段 `signed_plus_ten`，其值是 `value2` 加 10。
    *   `let product = value * value2`: 计算字段 `product`，其值是 `value` 和 `value2` 的乘积。
    *   这个结构体展示了虚拟字段如何进行算术运算。

5.  **`struct StructureWithConditionalValue`**:
    *   `0 [+4] UInt x`: 一个无符号整数。
    *   `if x < 0x8000_0000: let two_x = x * 2`: 如果 `x` 小于某个值，则定义一个条件虚拟字段 `two_x`。
    *   `let x_plus_one = x + 1`: 一个无条件虚拟字段。
    *   这个结构体展示了虚拟字段也可以是条件性的。

6.  **`struct StructureWithValueInCondition`**:
    *   `let two_x = x * 2`: 虚拟字段 `two_x`。
    *   `0 [+4] UInt x`: 一个无符号整数。
    *   `if two_x < 100: 4 [+4] UInt if_two_x_lt_100`: 条件字段的条件表达式中使用了虚拟字段 `two_x`。

7.  **`struct StructureWithValuesInLocation`**:
    *   `let two_x = x * 2`: 虚拟字段 `two_x`。
    *   `0 [+4] UInt x`: 一个无符号整数。
    *   `two_x [+4] UInt offset_two_x`: 字段的偏移量使用了虚拟字段 `two_x`。
    *   `4 [+two_x] UInt:32 size_two_x`: 字段的大小使用了虚拟字段 `two_x`。
    *   这个结构体展示了虚拟字段如何影响实际字段的偏移量和大小。

8.  **`struct StructureWithBoolValue`**:
    *   `let x_is_ten = x == 10`: 虚拟字段 `x_is_ten`，其值是布尔类型。
    *   `0 [+4] UInt x`: 一个无符号整数。

9.  **`struct StructureWithEnumValue`**:
    *   `enum Category`: 定义了一个枚举。
    *   `let x_size = x < 100 ? Category.SMALL : Category.LARGE`: 虚拟字段 `x_size`，其值是枚举类型，并使用了三元运算符。
    *   `0 [+4] UInt x`: 一个无符号整数。

10. **`struct StructureWithBitsWithValue`** 和 **`bits BitsWithValue`**:
    *   `bits BitsWithValue`: 定义了一个位域，其中包含一个虚拟字段 `sum`。
    *   `struct StructureWithBitsWithValue`: 包含 `BitsWithValue`，并引用其虚拟字段。
    *   这展示了位域中也可以定义虚拟字段，并且可以在外部引用。

11. **`struct StructureUsingForeignConstants`**:
    *   `StructureWithConstants.ten [+4] UInt x`: 字段的偏移量使用了另一个结构体中的常量虚拟字段。
    *   `let one_hundred = StructureWithConstants.twenty * 5`: 虚拟字段的计算使用了另一个结构体中的常量虚拟字段。
    *   这展示了虚拟字段可以跨结构体引用。

12. **`struct SubfieldOfAlias`**:
    *   `0 [+4] struct header`: 定义了一个内联结构体 `header`。
    *   `let h = header`: `header` 的别名。
    *   `let size = h.size`: 引用别名中的子字段。

13. **`struct RestrictedAlias`**:
    *   `if alias_switch > 10: let a_b_alias = a_b`: 条件虚拟字段，其定义依赖于另一个字段。

14. **`struct HasField`**:
    *   `if $present(x.y): let y = x.y`: 使用 `$present` 函数检查条件字段是否存在。
    *   `if $present(x): let x_has_y = $present(x.y)`: 检查整个条件结构体是否存在。
    *   这展示了如何使用 `$present` 函数来处理条件字段。

15. **`struct VirtualUnconditionallyUsesConditional`**:
    *   `if x == 0: 1 [+1] UInt xc`: 条件字段。
    *   `let x_nor_xc = x == 0 && xc == 0`: 虚拟字段的计算中使用了条件字段。

16. **`struct UsesSize`**:
    *   `0 [+1] bits r`: 一个位域。
    *   `let q_plus_bit_size = q + $size_in_bits`: 虚拟字段的计算中使用了 `$size_in_bits`。
    *   `let r_q_plus_byte_size = r.q + $size_in_bytes`: 虚拟字段的计算中使用了 `$size_in_bytes`。
    *   这展示了虚拟字段如何使用 Emboss 内置的大小函数。

17. **`struct UsesExternalSize`**:
    *   `x.$size_in_bytes [+StructureWithConstants.$size_in_bytes] StructureWithConstants y`: 字段的偏移量和大小都使用了另一个结构体的 `$size_in_bytes`。

18. **`struct ImplicitWriteBack`**:
    *   这个结构体包含一系列简单的算术运算虚拟字段，用于测试 Emboss 在处理这些表达式时的隐式回写行为。

**总结：**

`virtual_field.emb` 文件全面展示了 Emboss 中虚拟字段的强大功能和灵活性。它涵盖了：
*   定义常量、计算值和别名。
*   在虚拟字段中使用算术、布尔和枚举运算。
*   条件虚拟字段。
*   虚拟字段对实际字段偏移量和大小的影响。
*   跨结构体引用虚拟字段。
*   使用 `$present` 函数处理条件字段。
*   使用 Emboss 内置的大小函数。

这些特性使得 Emboss 能够描述更高级别的逻辑和数据转换，而无需在底层二进制布局中存储额外的数据，从而提高了 Emboss 定义的表达能力和代码的简洁性。

## Emboss Language Features Summary

Emboss 是一种用于定义二进制数据结构的语言，并能从中生成 C++、Python 等语言的代码。它提供了丰富的功能来精确描述内存布局、数据类型和复杂的数据关系。以下是 Emboss 的主要功能及其简单示例：

### 1. 基本数据类型与结构体 (Basic Data Types & Structures)

*   **整数类型 (`Int`, `UInt`)**: 支持不同位宽的有符号 (`Int`) 和无符号 (`UInt`) 整数。
    ```emboss
    struct BasicInts:
      0 [+1]  UInt  u8
      1 [+4]  Int   s32
    ```

*   **浮点数 (`Float`)**: 支持 IEEE 754 单精度和双精度浮点数。
    ```emboss
    struct BasicFloats:
      0 [+4]  Float  single_precision
      4 [+8]  Float  double_precision
    ```

*   **枚举 (`Enum`)**: 定义命名常量集合。
    ```emboss
    enum Status:
      OK      = 0
      ERROR   = 1
    ```

*   **二进制编码十进制 (`Bcd`)**: 支持 BCD 编码的整数。
    ```emboss
    struct BcdExample:
      0 [+2]  Bcd  two_digit_bcd
    ```

### 2. 内存布局控制 (Memory Layout Control)

*   **字节序 (Byte Order)**: 控制多字节字段的存储顺序（大端序或小端序）。
    ```emboss
    struct EndianExample:
      0 [+4]  UInt  little_endian_value  [byte_order: "LittleEndian"]
      4 [+4]  UInt  big_endian_value     [byte_order: "BigEndian"]
    ```

*   **位域 (`bits`)**: 在字节内部定义位级别的字段。
    ```emboss
    bits Flags:
      0 [+1]  Flag  is_set
      1 [+3]  UInt  version
    ```

*   **显式偏移量与大小**: 精确控制字段的起始偏移量和大小。
    ```emboss
    struct ExplicitLayout:
      0 [+4]  UInt  field_a
      4 [+2]  UInt  field_b
    ```

*   **`$next` 关键字**: 自动将字段放置在前一个字段的末尾。
    ```emboss
    struct NextExample:
      0     [+4]  UInt  first_field
      $next [+2]  UInt  second_field
    ```

### 3. 复杂数据结构 (Complex Data Structures)

*   **固定大小数组**: 定义包含固定数量元素的数组。
    ```emboss
    struct FixedArray:
      0 [+8]  UInt:8[8]  data_bytes
    ```

*   **动态大小数组**: 数组大小由其他字段的值决定。
    ```emboss
    struct DynamicArray:
      0 [+1]    UInt       count (c)
      1 [+c]    UInt:8[c]  data_bytes
    ```

*   **多维数组**: 定义多维数组。
    ```emboss
    struct MultiDimArray:
      0 [+9]  UInt:8[3][3]  matrix
    ```

*   **嵌套结构体**: 在一个结构体中包含另一个结构体的实例。
    ```emboss
    struct Inner:
      0 [+1]  UInt  value
    struct Outer:
      0 [+1]  Inner  inner_instance
    ```

*   **内联类型**: 在字段定义中直接定义匿名结构体或枚举。
    ```emboss
    struct InlineExample:
      0 [+1]  enum  Status:
        OK = 0
        ERROR = 1
    ```

### 4. 行为与逻辑 (Behavioral & Logical Features)

*   **条件字段 (Conditional Fields)**: 根据条件表达式决定是否包含某个字段。
    ```emboss
    struct ConditionalField:
      0 [+1]  UInt  type_id
      if type_id == 1:
        1 [+4]  UInt  payload_a
      if type_id == 2:
        1 [+8]  UInt  payload_b
    ```

*   **参数化结构体 (Parameterized Structures)**: 结构体接受参数，用于控制其内部定义。
    ```emboss
    struct Header(version: UInt):
      0 [+1]  UInt  magic
      if version == 2:
        1 [+1]  UInt  new_field
    ```

*   **虚拟字段 (Virtual Fields)**: 使用 `let` 关键字定义计算字段或别名，不占用实际内存。
    ```emboss
    struct VirtualField:
      0 [+4]  UInt  raw_value
      let doubled_value = raw_value * 2
      let alias_value = raw_value
    ```

*   **`[requires]` 属性**: 定义字段或结构体的约束条件，用于数据验证。
    ```emboss
    struct ValidatedData:
      0 [+1]  UInt  value  [requires: 0 <= this <= 100]
    ```

*   **`$present` 函数**: 检查条件字段是否存在。
    ```emboss
    struct CheckPresence:
      0 [+1]  UInt  flag
      if flag == 1:
        1 [+1]  UInt  optional_field
      let field_exists = $present(optional_field)
    ```

*   **`$size_in_bytes`, `$size_in_bits`**: 获取字段或结构体的大小。
    ```emboss
    struct SizedStruct:
      0 [+4]  UInt  data
      let total_bytes = $size_in_bytes
    ```

### 5. 代码生成控制 (Code Generation Control)

*   **C++ 命名空间控制**: 通过 `[(cpp) namespace]` 属性控制生成的 C++ 代码的命名空间。
    ```emboss
    [(cpp) namespace: "my_project::data"]
    struct MyData:
      0 [+1] UInt  field
    ```

*   **枚举命名约定 (Enum Case)**: 通过 `[(cpp) $default enum_case]` 或 `[(cpp) enum_case]` 控制生成的 C++ 枚举值的命名风格。
    ```emboss
    enum MyEnum:
      [(cpp) $default enum_case: "kCamelCase"]
      FIRST_VALUE = 0
      SECOND_VALUE = 1
    ```
    (例如，在 C++ 中可能生成 `kFirstValue`, `kSecondValue`)

*   **文本输出控制**: 通过 `[text_output: "Skip"]` 属性控制字段在文本表示中是否显示。
    ```emboss
    struct Loggable:
      0 [+4]  UInt  important_id
      4 [+4]  UInt  debug_info  [text_output: "Skip"]
    ```

### 6. 模块化 (Modularity)

*   **导入系统 (Import System)**: 允许从其他 Emboss 文件导入定义。
    ```emboss
    # main.emb 文件内容:
    import "other.emb" as other_module

    struct MainStruct:
      0 [+4]  other_module.ImportedStruct  data

    # other.emb 文件内容:
    struct ImportedStruct:
      0 [+4] UInt  id
    ```
