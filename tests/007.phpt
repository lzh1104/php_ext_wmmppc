--TEST--
wm_rc4() encode/decode test
--EXTENSIONS--
wmmppc
--FILE--
<?php

$key = 'my-secret-key';
$plaintext = 'Hello World';

$data1 = wm_rc4($key, $plaintext);

var_dump($data1);

$data2 = wm_rc4($key, hex2bin($data1));

var_dump($data2);
var_dump(hex2bin($data2));
?>
--EXPECT--
string(22) "2b30423125a06df90a3267"
string(22) "48656c6c6f20576f726c64"
string(11) "Hello World"