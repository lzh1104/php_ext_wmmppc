/* wmmppc extension for PHP */

#ifdef HAVE_CONFIG_H
# include <config.h>
#endif

#include "php.h"
#include "ext/standard/info.h"
#include "php_wmmppc.h"
#include "wmmppc_arginfo.h"

/* For compatibility with older PHP versions */
#ifndef ZEND_PARSE_PARAMETERS_NONE
#define ZEND_PARSE_PARAMETERS_NONE() \
	ZEND_PARSE_PARAMETERS_START(0, 0) \
	ZEND_PARSE_PARAMETERS_END()
#endif

/* {{{ void wm_rc4(string $key, string $data) */
PHP_FUNCTION(wm_rc4) {
    zend_string *key, *data;
    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STR(key)
        Z_PARAM_STR(data)
    ZEND_PARSE_PARAMETERS_END();

    char* output = NULL;
    size_t out_len = 0;

    int ret = wm_rc4_c(
        ZSTR_VAL(key), ZSTR_LEN(key),
        ZSTR_VAL(data), ZSTR_LEN(data),
        &output, &out_len
    );

    if (ret != 0 || output == NULL) {
        if (output) free(output);
        RETURN_FALSE;
    }

    // 返回字符串（PHP 会复制内容，无需担心指针生命周期）
    RETVAL_STRINGL(output, out_len);
    free(output); // 释放 C 分配的内存
}
/* }}} */


PHP_FUNCTION(wm_compress) {
    zend_string *key, *data;
    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STR(key)
        Z_PARAM_STR(data)
    ZEND_PARSE_PARAMETERS_END();

    char* output = NULL;
    size_t out_len = 0;

    int ret = wm_compress_c(
        ZSTR_VAL(key), ZSTR_LEN(key),
        ZSTR_VAL(data), ZSTR_LEN(data),
        &output, &out_len
    );

    if (ret != 0 || output == NULL) {
        if (output) free(output);
        RETURN_FALSE;
    }

    // 返回字符串（PHP 会复制内容，无需担心指针生命周期）
    RETVAL_STRINGL(output, out_len);
    free(output); // 释放 C 分配的内存
}


PHP_FUNCTION(wm_decompress) {
    zend_string *key, *data;
    
	ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STR(key)
        Z_PARAM_STR(data)
    ZEND_PARSE_PARAMETERS_END();

    char* output = NULL;
    size_t out_len = 0;

    int ret = wm_decompress_c(
        ZSTR_VAL(key), ZSTR_LEN(key),
        ZSTR_VAL(data), ZSTR_LEN(data),
        &output, &out_len
    );

    if (ret != 0 || output == NULL) {
        if (output) free(output);
        RETURN_FALSE;
    }

    // 返回字符串（PHP 会复制内容，无需担心指针生命周期）
    RETVAL_STRINGL(output, out_len);
    free(output); // 释放 C 分配的内存
}

/* {{{ PHP_RINIT_FUNCTION */
PHP_RINIT_FUNCTION(wmmppc)
{
#if defined(ZTS) && defined(COMPILE_DL_WMMPPC)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif

	return SUCCESS;
}
/* }}} */

/* {{{ PHP_MINFO_FUNCTION */
PHP_MINFO_FUNCTION(wmmppc)
{
	php_info_print_table_start();
	php_info_print_table_row(2, "wmmppc support", "enabled");
	php_info_print_table_end();
}
/* }}} */

/* {{{ wmmppc_module_entry */
zend_module_entry wmmppc_module_entry = {
	STANDARD_MODULE_HEADER,
	"wmmppc",					/* Extension name */
	ext_functions,					/* zend_function_entry */
	PHP_MINIT(wmmppc),			/* PHP_MINIT - Module initialization */
	NULL,							/* PHP_MSHUTDOWN - Module shutdown */
	PHP_RINIT(wmmppc),			/* PHP_RINIT - Request initialization */
	NULL,							/* PHP_RSHUTDOWN - Request shutdown */
	PHP_MINFO(wmmppc),			/* PHP_MINFO - Module info */
	PHP_WMMPPC_VERSION,		/* Version */
	STANDARD_MODULE_PROPERTIES
};
/* }}} */

#ifdef COMPILE_DL_WMMPPC
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(wmmppc)
#endif
