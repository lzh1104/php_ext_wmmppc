--TEST--
wm_compress() Basic test
--EXTENSIONS--
wmmppc
--FILE--
<?php
var_dump(wm_compress('123456', '123456'));
?>
--EXPECT--
string(16) "313233343536f000"
