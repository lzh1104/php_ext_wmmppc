/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 047b55316dc8665c4357e25331230e1e29180956 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_wm_rc4, 0, 2, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, key, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_wm_compress arginfo_wm_rc4

#define arginfo_wm_decompress arginfo_wm_rc4


ZEND_FUNCTION(wm_rc4);
ZEND_FUNCTION(wm_compress);
ZEND_FUNCTION(wm_decompress);


static const zend_function_entry ext_functions[] = {
	ZEND_FE(wm_rc4, arginfo_wm_rc4)
	ZEND_FE(wm_compress, arginfo_wm_compress)
	ZEND_FE(wm_decompress, arginfo_wm_decompress)
	ZEND_FE_END
};
