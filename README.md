# wmmppc

`wmmppc` 是一个 PHP 扩展（当前版本 `0.1.0`），用 C + C++ 混合编写，向 PHP 暴露 3 个全局函数，提供 RC4 对称加密与 MPPC 流压缩/解压能力。底层算法来自 GNET 网络库（`Security` / `Octets` / `streamcompress`）。

## 功能概述

| 函数 | 功能 | 底层实现 |
| --- | --- | --- |
| `wm_rc4()` | RC4 加/解密（对称） | `ARCFOURSECURITY` |
| `wm_compress()` | MPPC 压缩，再做 RC4 | `COMPRESSARCFOURSECURITY` |
| `wm_decompress()` | 先 RC4 解密，再 MPPC 解压 | `DECOMPRESSARCFOURSECURITY` |

> 三个函数都是**对称**的：同一 `key` 下，加密与解密使用同一函数。

## 数据格式约定

- **参数与返回值都是 PHP 字符串**，但内容是**二进制数据**（可能包含 `\x00`）。
- **输入（`$key` 与 `$data`）按原始字节解释**，三个函数一致，不做任何 hex 解码。
- **返回值一律编码为小写十六进制字符串**（`Octets::toHexString()`），长度是原始字节的两倍，可安全跨 PHP 字符串边界、直接存入文本字段。
- 因此，若要把某个函数的输出再喂给另一个函数（如把 `wm_compress()` 的结果交给 `wm_decompress()`），需先用 `hex2bin()` 还原成原始字节。

数据流：

```
明文(原始字节) --wm_compress--> 压缩+加密(原始字节) --toHexString--> 十六进制字符串
十六进制字符串 --hex2bin--> 压缩+加密(原始字节) --wm_decompress--> 明文(原始字节) --toHexString--> 十六进制字符串
```

## 环境要求

- PHP 8.x（已在 PHP 8.4.5 ZTS / MSVC x64 上验证）
- 支持 C++17 的编译器（扩展含 C++ 源码，需要 C++ 运行时）

## 构建与安装

### Linux / macOS

```bash
phpize
./configure --enable-wmmppc
make
make install
```

`config.m4` 中已声明 `PHP_REQUIRE_CXX()` 并链接 `stdc++`，会与 `wmmppc.c` 一起编译 `octets.cpp` / `security.cpp` / `wm_wrapper.cpp`。

### Windows

使用 PHP SDK（Windows 构建版）与 MSVC，通过 `config.w32` 构建：

```bat
phpize
configure --enable-wmmppc
nmake
```

`config.w32` 已设置 `/EHsc`（C++ 异常）与 `/std:c++17`。

加载：在 `php.ini` 中加入

```ini
extension=wmmppc
```

## API 参考

### wm_rc4()

RC4 对称加解密。

```
wm_rc4(string $key, string $data): string|false
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| `$key` | `string` | 对称密钥，任意长度字节串。 |
| `$data` | `string` | 待处理数据（原始字节）。 |

**返回值**：处理结果的**小写十六进制字符串**；失败时返回 `false`。

**示例**

```php
<?php
$out = wm_rc4('123456', '123456');
var_dump($out);                              // string(12) "31ca4d531105"

$back = wm_rc4('123456', hex2bin($out));     // 对称：解密用同一个函数
var_dump($back);                             // string(12) "313233343536"
```

> 解密得到的是**明文的十六进制字符串**（`"123456"` 的 hex 即 `313233343536`），如需原始字节再用 `hex2bin()` 还原。

### wm_compress()

先做 MPPC 流压缩，再用 RC4 加密。

```
wm_compress(string $key, string $data): string|false
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| `$key` | `string` | 对称密钥。 |
| `$data` | `string` | 待压缩的原始字节。 |

**返回值**：压缩并加密后的**小写十六进制字符串**；失败时返回 `false`。

**示例**

```php
<?php
$out = wm_compress('123456', '123456');
var_dump($out);              // string(16) "31ca4d531105e59c"
```

### wm_decompress()

先用 RC4 解密，再做 MPPC 解压。

```
wm_decompress(string $key, string $data): string|false
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| `$key` | `string` | 对称密钥。 |
| `$data` | `string` | 压缩+加密后的数据（原始字节，通常是 `hex2bin()` 的结果）。 |

**返回值**：解压结果的**小写十六进制字符串**；失败时返回 `false`。

**示例**

```php
<?php
$packed = wm_compress('123456', '123456');   // 十六进制字符串
$plain  = wm_decompress('123456', hex2bin($packed));
var_dump($plain);            // string(12) "313233343536"
```

## 测试

扩展自带 `.phpt` 测试位于 `tests/`：

```bash
make test
# 或
php run-tests.php -d extension=modules/wmmppc.so tests
```

| 文件 | 覆盖内容 |
| --- | --- |
| `001.phpt` | 扩展是否成功加载 |
| `002.phpt` | `wm_compress()` / `wm_decompress()` 整链往返 |
| `003.phpt` | `wm_rc4()` 基本行为（已知答案测试） |
| `004.phpt` | `wm_compress()` 基本行为（已知答案测试） |
| `005.phpt` | `wm_compress()` 参数名与类型（反射） |
| `006.phpt` | `wm_decompress()` 基本行为 |
| `007.phpt` | `wm_rc4()` 编解码往返 |

> 期望值已对照标准 RC4 参考实现复算；空 key / 空 data 等边界用例待补，详见 [修正计划.md](修正计划.md) 的 P2-7。

## 目录结构

| 文件 | 职责 |
| --- | --- |
| `wmmppc.c` | PHP 函数入口：参数解析、调用桥接层、返回字符串、释放内存 |
| `wmmppc.stub.php` | 函数签名 stub（生成 arginfo 的源） |
| `wmmppc_arginfo.h` | 由 stub 生成的 arginfo 头文件 |
| `wm_wrapper.cpp` | `extern "C"` 桥接层：捕获 C++ 异常，用 `malloc` 返回输出缓冲 |
| `security.h` / `security.cpp` | `Security` 体系与工厂，以及 `wm_rc4` / `wm_compress` / `wm_decompress` 的实现 |
| `octets.h` / `octets.cpp` | 引用计数字节缓冲 `Octets`，含 hex 编码 |
| `streamcompress.h` | MPPC 流式压缩 `Compress` 与解压 `Decompress` |
| `byteorder.h` | 字节序转换（已由汇编实现改为可移植的位运算） |
| `php_wmmppc.h` | 模块头：版本、C 桥接函数声明 |
| `config.m4` / `config.w32` | Unix / Windows 构建配置 |

## 已知限制

- **不要传入空 `$key`**：会触发 `ARCFourSecurity::SetParameter` 中的整数除零，导致进程崩溃（详见 [修正计划.md](修正计划.md) 的 P0-3，尚未修复）。
- `wm_compress()` / `wm_decompress()` 对空 `$data` 的返回值取决于平台的 `malloc(0)` 行为（空串或 `false`），见 P2-7。

其余历史缺陷（RC4 未真正生效、每次调用内存泄漏等）均已修复，完整问题清单与修复记录见 **[修正计划.md](修正计划.md)**。
