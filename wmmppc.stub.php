<?php

/**
 * @generate-class-entries
 * @undocumentable
 */

function wm_rc4(string $key, string $data): string {}

function wm_compress(string $key, string $data): string {}

function wm_decompress(string $key, string $data): string {}

class Octets
{
    public function __construct(string $data = "") {}

    public function size(): int {}

    public function capacity(): int {}

    public function isEmpty(): bool {}

    public function reserve(int $size): void {}

    public function resize(int $size): void {}

    public function clear(): void {}

    public function replace(string $data): void {}

    public function append(string $data): void {}

    public function insert(int $position, string $data): void {}

    public function erase(int $position, int $length): void {}

    public function toString(): string {}

    public function toHexString(): string {}

    public function equals(Octets $other): bool {}
}

class OctetStream extends Octets
{
    public function __construct(string $data = "") {}

    public function clear(): void {}

    public function tell(): int {}

    public function seek(int $position): OctetStream {}

    public function rewind(): OctetStream {}

    public function eof(): bool {}

    public function push_byte(int $value): OctetStream {}

    public function push_int16(int $value): OctetStream {}

    public function push_int32(int $value): OctetStream {}

    public function push_int64(int $value): OctetStream {}

    public function push_float(float $value): OctetStream {}

    public function push_double(float $value): OctetStream {}

    public function push_string(string $value): OctetStream {}

    public function push_octets(Octets $value): OctetStream {}

    public function insert_byte(int $position, int $value): OctetStream {}

    public function insert_int16(int $position, int $value): OctetStream {}

    public function insert_int32(int $position, int $value): OctetStream {}

    public function insert_int64(int $position, int $value): OctetStream {}

    public function insert_float(int $position, float $value): OctetStream {}

    public function insert_double(int $position, float $value): OctetStream {}

    public function insert_string(int $position, string $value): OctetStream {}

    public function insert_octets(int $position, Octets $value): OctetStream {}

    public function get_byte(): int {}

    public function get_int16(): int {}

    public function get_int32(): int {}

    public function get_int64(): int {}

    public function get_float(): float {}

    public function get_double(): float {}

    public function get_string(): string {}

    public function get_octets(): Octets {}
}
