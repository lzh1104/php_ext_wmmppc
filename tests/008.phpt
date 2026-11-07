--TEST--
Octets and OctetStream classes
--EXTENSIONS--
wmmppc
--FILE--
<?php
$o = new Octets("hello");
var_dump($o->size(), $o->isEmpty(), $o->toString(), $o->toHexString());

$o->append(" world");
$o->insert(0, ">>");
$o->erase(0, 2);
var_dump($o->toString());

$copy = clone $o;
$copy->append("!");
var_dump($o->toString(), $copy->toString(), $o->equals($copy));

$stream = new OctetStream();
$stream->push_byte(0x41);
$stream->push_int16(0x0203);
$stream->push_int32(0x04050607);
var_dump($stream->size(), $stream->toHexString());
var_dump($stream instanceof Octets, $stream->tell(), $stream->eof());

$stream->rewind();
var_dump($stream->get_byte(), $stream->get_int16(), $stream->get_int32());
var_dump($stream->eof());

$s2 = new OctetStream();
$s2->push_string("abc")->rewind();
$octets = $s2->get_octets();
var_dump($octets->toString());

try {
    $s2->get_int32();
} catch (ValueError $e) {
    echo $e->getMessage(), "\n";
}
?>
--EXPECT--
int(5)
bool(false)
string(5) "hello"
string(10) "68656c6c6f"
string(11) "hello world"
string(11) "hello world"
string(12) "hello world!"
bool(false)
int(7)
string(14) "41020304050607"
bool(true)
int(0)
bool(false)
int(65)
int(515)
int(67438087)
bool(true)
string(3) "abc"
read past end of stream
