/* Keep this file in sync with wmmppc.stub.php.
 * Note: the Octets / OctetStream sections are maintained by hand (gen_stub.php
 * requires downloading PHP-Parser from the network). */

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

/* {{{ Octets */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_Octets___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, data, IS_STRING, 0, "\"\"")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Octets_size, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Octets_capacity arginfo_class_Octets_size

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Octets_isEmpty, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Octets_reserve, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Octets_resize arginfo_class_Octets_reserve

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Octets_clear, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Octets_replace, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Octets_append arginfo_class_Octets_replace

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Octets_insert, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Octets_erase, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, length, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Octets_toString, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_Octets_toHexString arginfo_class_Octets_toString

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_Octets_equals, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, other, Octets, 0)
ZEND_END_ARG_INFO()

/* }}} */

/* {{{ OctetStream */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_OctetStream___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, data, IS_STRING, 0, "\"\"")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_OctetStream_clear, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_OctetStream_tell, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_OctetStream_seek, 0, 1, OctetStream, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_OctetStream_rewind, 0, 0, OctetStream, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_OctetStream_eof, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_OctetStream_push_byte, 0, 1, OctetStream, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_OctetStream_push_int16 arginfo_class_OctetStream_push_byte
#define arginfo_class_OctetStream_push_int32 arginfo_class_OctetStream_push_byte
#define arginfo_class_OctetStream_push_int64 arginfo_class_OctetStream_push_byte

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_OctetStream_push_float, 0, 1, OctetStream, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_OctetStream_push_double arginfo_class_OctetStream_push_float

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_OctetStream_push_string, 0, 1, OctetStream, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_OctetStream_push_octets, 0, 1, OctetStream, 0)
	ZEND_ARG_OBJ_INFO(0, value, Octets, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_OctetStream_insert_byte, 0, 2, OctetStream, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_OctetStream_insert_int16 arginfo_class_OctetStream_insert_byte
#define arginfo_class_OctetStream_insert_int32 arginfo_class_OctetStream_insert_byte
#define arginfo_class_OctetStream_insert_int64 arginfo_class_OctetStream_insert_byte

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_OctetStream_insert_float, 0, 2, OctetStream, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_OctetStream_insert_double arginfo_class_OctetStream_insert_float

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_OctetStream_insert_string, 0, 2, OctetStream, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_OctetStream_insert_octets, 0, 2, OctetStream, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, value, Octets, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_OctetStream_get_byte, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_OctetStream_get_int16 arginfo_class_OctetStream_get_byte
#define arginfo_class_OctetStream_get_int32 arginfo_class_OctetStream_get_byte
#define arginfo_class_OctetStream_get_int64 arginfo_class_OctetStream_get_byte

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_OctetStream_get_float, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_OctetStream_get_double arginfo_class_OctetStream_get_float

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_OctetStream_get_string, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_OctetStream_get_octets, 0, 0, Octets, 0)
ZEND_END_ARG_INFO()

/* }}} */

ZEND_METHOD(Octets, __construct);
ZEND_METHOD(Octets, size);
ZEND_METHOD(Octets, capacity);
ZEND_METHOD(Octets, isEmpty);
ZEND_METHOD(Octets, reserve);
ZEND_METHOD(Octets, resize);
ZEND_METHOD(Octets, clear);
ZEND_METHOD(Octets, replace);
ZEND_METHOD(Octets, append);
ZEND_METHOD(Octets, insert);
ZEND_METHOD(Octets, erase);
ZEND_METHOD(Octets, toString);
ZEND_METHOD(Octets, toHexString);
ZEND_METHOD(Octets, equals);

ZEND_METHOD(OctetStream, __construct);
ZEND_METHOD(OctetStream, clear);
ZEND_METHOD(OctetStream, tell);
ZEND_METHOD(OctetStream, seek);
ZEND_METHOD(OctetStream, rewind);
ZEND_METHOD(OctetStream, eof);
ZEND_METHOD(OctetStream, push_byte);
ZEND_METHOD(OctetStream, push_int16);
ZEND_METHOD(OctetStream, push_int32);
ZEND_METHOD(OctetStream, push_int64);
ZEND_METHOD(OctetStream, push_float);
ZEND_METHOD(OctetStream, push_double);
ZEND_METHOD(OctetStream, push_string);
ZEND_METHOD(OctetStream, push_octets);
ZEND_METHOD(OctetStream, insert_byte);
ZEND_METHOD(OctetStream, insert_int16);
ZEND_METHOD(OctetStream, insert_int32);
ZEND_METHOD(OctetStream, insert_int64);
ZEND_METHOD(OctetStream, insert_float);
ZEND_METHOD(OctetStream, insert_double);
ZEND_METHOD(OctetStream, insert_string);
ZEND_METHOD(OctetStream, insert_octets);
ZEND_METHOD(OctetStream, get_byte);
ZEND_METHOD(OctetStream, get_int16);
ZEND_METHOD(OctetStream, get_int32);
ZEND_METHOD(OctetStream, get_int64);
ZEND_METHOD(OctetStream, get_float);
ZEND_METHOD(OctetStream, get_double);
ZEND_METHOD(OctetStream, get_string);
ZEND_METHOD(OctetStream, get_octets);

static const zend_function_entry class_Octets_methods[] = {
	ZEND_ME(Octets, __construct, arginfo_class_Octets___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, size, arginfo_class_Octets_size, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, capacity, arginfo_class_Octets_capacity, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, isEmpty, arginfo_class_Octets_isEmpty, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, reserve, arginfo_class_Octets_reserve, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, resize, arginfo_class_Octets_resize, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, clear, arginfo_class_Octets_clear, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, replace, arginfo_class_Octets_replace, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, append, arginfo_class_Octets_append, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, insert, arginfo_class_Octets_insert, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, erase, arginfo_class_Octets_erase, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, toString, arginfo_class_Octets_toString, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, toHexString, arginfo_class_Octets_toHexString, ZEND_ACC_PUBLIC)
	ZEND_ME(Octets, equals, arginfo_class_Octets_equals, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_OctetStream_methods[] = {
	ZEND_ME(OctetStream, __construct, arginfo_class_OctetStream___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, clear, arginfo_class_OctetStream_clear, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, tell, arginfo_class_OctetStream_tell, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, seek, arginfo_class_OctetStream_seek, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, rewind, arginfo_class_OctetStream_rewind, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, eof, arginfo_class_OctetStream_eof, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, push_byte, arginfo_class_OctetStream_push_byte, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, push_int16, arginfo_class_OctetStream_push_int16, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, push_int32, arginfo_class_OctetStream_push_int32, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, push_int64, arginfo_class_OctetStream_push_int64, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, push_float, arginfo_class_OctetStream_push_float, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, push_double, arginfo_class_OctetStream_push_double, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, push_string, arginfo_class_OctetStream_push_string, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, push_octets, arginfo_class_OctetStream_push_octets, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, insert_byte, arginfo_class_OctetStream_insert_byte, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, insert_int16, arginfo_class_OctetStream_insert_int16, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, insert_int32, arginfo_class_OctetStream_insert_int32, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, insert_int64, arginfo_class_OctetStream_insert_int64, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, insert_float, arginfo_class_OctetStream_insert_float, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, insert_double, arginfo_class_OctetStream_insert_double, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, insert_string, arginfo_class_OctetStream_insert_string, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, insert_octets, arginfo_class_OctetStream_insert_octets, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, get_byte, arginfo_class_OctetStream_get_byte, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, get_int16, arginfo_class_OctetStream_get_int16, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, get_int32, arginfo_class_OctetStream_get_int32, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, get_int64, arginfo_class_OctetStream_get_int64, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, get_float, arginfo_class_OctetStream_get_float, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, get_double, arginfo_class_OctetStream_get_double, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, get_string, arginfo_class_OctetStream_get_string, ZEND_ACC_PUBLIC)
	ZEND_ME(OctetStream, get_octets, arginfo_class_OctetStream_get_octets, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_Octets(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "Octets", class_Octets_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	return class_entry;
}

static zend_class_entry *register_class_OctetStream(zend_class_entry *class_entry_Octets)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "OctetStream", class_OctetStream_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_Octets, 0);

	return class_entry;
}
