# Octets 与 OctetStream

`wmmppc` 0.1.0 起，扩展在 PHP 层暴露两个二进制缓冲区类，底层分别对应 GNET 的 `Octets` 与 `OctetStream`。

## 概述

| 类 | 作用 | 底层 C++ 类型 |
| --- | --- | --- |
| `Octets` | 引用计数字节缓冲区（写时复制） | `GNET::Octets`（[octets.h](octets.h)） |
| `OctetStream` | 在 `Octets` 之上增加读写游标的流式缓冲区 | `GNET::OctetStream`（[octetstream.h](octetstream.h)） |

类关系：

```
Octets
  └── OctetStream
```

`OctetStream` 的父类方法（`size()` / `toString()` / `append()` 等）都作用在同一个底层缓冲区上，因此 `$stream instanceof Octets === true`。

> 三个 `wm_*` 函数仍然只接受 `string` 参数，本组类不会改变它们的签名。若要把缓冲区交给 `wm_rc4()` 等函数，请先调用 `toString()`。

## 数据模型与字节序约定

- 缓冲区中保存的是**原始字节**，构造、`replace()`、`append()`、`insert()` 的字符串参数都按原始字节解释，不做 hex/base64 解码。
- `OctetStream` 的多字节整数与浮点按**大端（网络字节序）**写入，与 GNET `OctetStream` 一致。
- `push_string()` / `get_string()`、`push_octets()` / `get_octets()` 会先写入/读取一个 **int32 长度前缀**，随后才是内容。
- 整数参数在写入时会按目标宽度截断（例如 `push_byte()` 只保留低 8 位，`push_int16()` 保留低 16 位），负值按二进制补码写入。
- 浮点按“先取 IEEE-754 位模式、再按对应整数宽度做字节序转换”的方式存储，`push_float()` 对应 `get_float()`、`push_double()` 对应 `get_double()`，往返一致。

## Octets

### 方法

| 方法 | 返回值 | 说明 |
| --- | --- | --- |
| `__construct(string $data = "")` | — | 用给定字节初始化；省略参数则得到空缓冲区。 |
| `size(): int` | `int` | 当前长度（字节）。 |
| `capacity(): int` | `int` | 已分配容量，供 `reserve()` 观察。 |
| `isEmpty(): bool` | `bool` | 长度是否为 0。 |
| `reserve(int $size): void` | — | 预分配至少 `$size` 字节容量，不改变长度；`$size` 不能为负。 |
| `resize(int $size): void` | — | 调整长度；扩容时新增的字节会被清零，缩容则截断尾部。`$size` 不能为负。 |
| `clear(): void` | — | 清空内容（长度归零）。 |
| `replace(string $data): void` | — | 用新内容整体替换。 |
| `append(string $data): void` | — | 在末尾追加字节，等价于 `insert(size(), $data)`。 |
| `insert(int $position, string $data): void` | — | 在 `$position`（0 到 `size()` 之间，含端点）插入字节。 |
| `erase(int $position, int $length): void` | — | 删除 `[$position, $position + $length)` 区间；区间必须合法。 |
| `toString(): string` | `string` | 返回原始二进制字节（可能含 `\x00`）。 |
| `toHexString(): string` | `string` | 返回小写十六进制字符串，长度为字节数的两倍。 |
| `equals(Octets $other): bool` | `bool` | 逐字节比较，长度相同且内容一致时返回 `true`。`OctetStream` 也可作为参数。 |

### 示例

```php
<?php
$o = new Octets("hello");
var_dump($o->size());        // int(5)
var_dump($o->isEmpty());     // bool(false)
var_dump($o->toHexString()); // string(10) "68656c6c6f"

$o->append(" world");
$o->insert(0, ">>");
$o->erase(0, 2);
var_dump($o->toString());    // string(11) "hello world"

$copy = clone $o;
$copy->append("!");
var_dump($o->toString());    // string(11) "hello world"
var_dump($copy->toString()); // string(12) "hello world!"
var_dump($o->equals($copy)); // bool(false)
```

`clone` 复制的是缓冲区内容（底层写时复制，首次修改才会真正分离），两个对象随后互不影响。

## OctetStream

`OctetStream` 继承 `Octets`，额外维护一个读写游标：

- `push_*` / `insert_*` 只修改数据，**不会移动游标**；
- `get_*` 从游标处读取并前移游标；
- `insert_*` / 继承来的 `insert()` / `erase()` 也**不会自动调整游标**（与 GNET 行为一致），插入或删除游标之前的数据后，需要自行 `seek()` 校正。

### 游标方法

| 方法 | 返回值 | 说明 |
| --- | --- | --- |
| `__construct(string $data = "")` | — | 用给定字节初始化，游标归零。 |
| `tell(): int` | `int` | 当前游标位置。 |
| `seek(int $position): OctetStream` | `$this` | 定位到 `0..size()`（含端点）；越界抛 `ValueError`。 |
| `rewind(): OctetStream` | `$this` | 游标归零。 |
| `eof(): bool` | `bool` | 游标是否已到达末尾（`tell() >= size()`）。 |
| `clear(): void` | — | 清空数据并把游标归零（覆盖父类行为）。 |

### 写入方法（返回 `$this`，可链式调用）

| 追加 | 指定位置插入 | 写入内容 |
| --- | --- | --- |
| `push_byte(int $value)` | `insert_byte(int $position, int $value)` | 1 字节 |
| `push_int16(int $value)` | `insert_int16(int $position, int $value)` | 2 字节，大端 |
| `push_int32(int $value)` | `insert_int32(int $position, int $value)` | 4 字节，大端 |
| `push_int64(int $value)` | `insert_int64(int $position, int $value)` | 8 字节，大端 |
| `push_float(float $value)` | `insert_float(int $position, float $value)` | 4 字节 |
| `push_double(float $value)` | `insert_double(int $position, float $value)` | 8 字节 |
| `push_string(string $value)` | `insert_string(int $position, string $value)` | int32 长度 + 内容 |
| `push_octets(Octets $value)` | `insert_octets(int $position, Octets $value)` | int32 长度 + 内容 |

### 读取方法

| 方法 | 返回值 | 说明 |
| --- | --- | --- |
| `get_byte(): int` | `0..255` | 读 1 字节。 |
| `get_int16(): int` | `int` | 读 2 字节大端整数。 |
| `get_int32(): int` | `int` | 读 4 字节大端整数。 |
| `get_int64(): int` | `int` | 读 8 字节大端整数；超出 `PHP_INT_MAX` 的值会以负数呈现。 |
| `get_float(): float` | `float` | 读 4 字节浮点。 |
| `get_double(): float` | `float` | 读 8 字节浮点。 |
| `get_string(): string` | `string` | 读 int32 长度前缀，再取对应字节数。 |
| `get_octets(): Octets` | `Octets` | 同上，但返回 `Octets` 对象。 |

### 示例

```php
<?php
$s = new OctetStream();
$s->push_byte(0x41)
  ->push_int16(0x0203)
  ->push_int32(0x04050607)
  ->push_int64(0x08090A0B0C0D0E0F)
  ->push_float(1.5)
  ->push_double(2.25)
  ->push_string("abc");

var_dump($s->size());        // int(34)
var_dump($s->tell());        // int(0)（push 不移动游标）
var_dump($s instanceof Octets); // bool(true)

$s->rewind();
var_dump($s->get_byte());    // int(65)
var_dump($s->get_int16());   // int(515)
var_dump($s->get_int32());   // int(67438087)
var_dump($s->get_int64());   // int(579005069656919567)
var_dump($s->get_float());   // float(1.5)
var_dump($s->get_double());  // float(2.25)
var_dump($s->get_string());  // string(3) "abc"
var_dump($s->eof());         // bool(true)
```

### 读取 `Octets` 返回值

```php
<?php
$s = new OctetStream();
$s->push_string("xyz")->rewind();

$payload = $s->get_octets();
var_dump($payload instanceof Octets); // bool(true)
var_dump($payload->toString());       // string(3) "xyz"
```

## 错误与异常

以下情况抛出 `ValueError`（继承自 `Error`，可用 `catch (ValueError $e)` 捕获）：

| 场景 | 示例 |
| --- | --- |
| 读取越界 | 剩余字节不足时调用 `get_int32()`，消息为 `read past end of stream` |
| `seek()` 超出 `0..size()` | `seek(-1)`、`seek(size() + 1)` |
| `insert()` / `insert_*()` 位置越界 | `position < 0` 或 `position > size()` |
| `erase()` 区间非法 | 负值，或 `position + length > size()` |
| `reserve()` / `resize()` 传入负数 | `resize(-1)` |

```php
<?php
$s = new OctetStream();
$s->push_string("abc")->rewind();
$s->get_octets();

try {
    $s->get_int32();
} catch (ValueError $e) {
    echo $e->getMessage(), "\n"; // read past end of stream
}
```

## 类关系与类型

- `OctetStream` 是 `Octets` 的子类，因此所有接受 `Octets` 参数的方法（`equals()`、`push_octets()`、`insert_octets()`）也能接收 `OctetStream`。
- 两个类的对象都支持 `clone`；`OctetStream` 的克隆会同时复制数据与游标位置。
- 不支持动态属性，请只通过上述方法读写缓冲区。

## 实现说明

- 类在模块初始化（`PHP_MINIT`）阶段注册，见 [wmmppc_classes.cpp](wmmppc_classes.cpp)。
- 每个 PHP 对象持有一个堆上的 C++ 对象（`GNET::Octets` 或 `GNET::OctetStream`），在对象析构时释放；`clone` 通过对象处理器复制底层缓冲区。
- PHP 类继承关系与 C++ 继承关系一致：`OctetStream` 的底层对象是 `GNET::OctetStream`，父类方法通过基类子对象访问同一份数据。
- 方法签名定义在 [wmmppc.stub.php](wmmppc.stub.php)，arginfo 在 [wmmppc_arginfo.h](wmmppc_arginfo.h)。
- Windows 构建需要 `/EHsc`（C++ 异常）与 `/utf-8`，已在 [config.w32](config.w32) 中配置。

## 完整示例：构造并解析一个二进制协议包

```php
<?php
// 组包：magic(int32) + version(int16) + name(string) + payload(octets)
$packet = new OctetStream();
$packet->push_int32(0x4D4D5050)   // "MMPP"
       ->push_int16(1)
       ->push_string("player")
       ->push_octets(new Octets("hello"));

// 传输/落盘时取原始字节或十六进制
$raw = $packet->toString();
echo $packet->toHexString(), "\n";

// 解包
$in = new OctetStream($raw);
var_dump($in->get_int32());      // int(1296912464)
var_dump($in->get_int16());      // int(1)
var_dump($in->get_string());     // string(6) "player"
var_dump($in->get_octets()->toString()); // string(5) "hello"
var_dump($in->eof());            // bool(true)
```
