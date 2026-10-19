--TEST--
wm_decompress() Basic test
--EXTENSIONS--
wmmppc
--FILE--
<?php
var_dump(hex2bin(wm_decompress('my-secret-key', hex2bin('2b30423125a06df90a32675022'))));
?>
--EXPECT--
string(11) "Hello World"