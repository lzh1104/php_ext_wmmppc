--TEST--
wm_compress,wm_decompress full
--EXTENSIONS--
wmmppc
--FILE--
<?php

$str = 'Hello World';

$str1 = bin2hex($str);

echo $str1; echo "\r\n";

$key = 'my-secret-key';

$data1 = wm_compress($key, $str);

print_r($data1);

echo "\r\n";

$data2 = wm_decompress($key, hex2bin($data1));

echo $data2; echo "\r\n";
echo hex2bin($data2); echo "\r\n";
?>
--EXPECT--
48656c6c6f20576f726c64
2b30423125a06df90a32675022
48656c6c6f20576f726c64
Hello World