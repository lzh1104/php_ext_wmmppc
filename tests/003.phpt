--TEST--
wm_rc4() Basic test
--EXTENSIONS--
wmmppc
--FILE--
<?php
var_dump(wm_rc4('123456', '123456'));
?>
--EXPECT--
string(12) "31ca4d531105"
