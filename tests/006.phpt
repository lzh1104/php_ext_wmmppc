--TEST--
wm_decompress() Basic test
--EXTENSIONS--
wmmppc
--FILE--
<?php
var_dump(wm_decompress('123456', hex2bin('313233343536f000')));
?>
--EXPECT--
string(12) "313233343536"