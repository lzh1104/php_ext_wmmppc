--TEST--
wm_compress() Parameters test
--EXTENSIONS--
wmmppc
--FILE--
<?php
// 反射可见参数名和类型
$rf = new ReflectionFunction('wm_compress');
var_dump($rf->getParameters()); 
?>
--EXPECT--
array(2) {
  [0]=>
  object(ReflectionParameter)#2 (1) {
    ["name"]=>
    string(3) "key"
  }
  [1]=>
  object(ReflectionParameter)#3 (1) {
    ["name"]=>
    string(4) "data"
  }
}
