/* wmmppc extension for PHP */

#ifndef PHP_WMMPPC_H
# define PHP_WMMPPC_H

extern zend_module_entry wmmppc_module_entry;
# define phpext_wmmppc_ptr &wmmppc_module_entry

PHP_MINIT_FUNCTION(wmmppc);

# define PHP_WMMPPC_VERSION "0.1.0"

# if defined(ZTS) && defined(COMPILE_DL_WMMPPC)
ZEND_TSRMLS_CACHE_EXTERN()
# define _REENTRANT_
# endif

extern int wm_rc4_c(
    const char* key,      size_t key_len,
    const char* data,     size_t data_len,
    char** output_buffer, size_t* output_len
);

// 声明外部 C 函数
extern int wm_compress_c(
    const char* key,      size_t key_len,
    const char* data,     size_t data_len,
    char** output_buffer, size_t* output_len
);

extern int wm_decompress_c(
    const char* key,      size_t key_len,
    const char* data,     size_t data_len,
    char** output_buffer, size_t* output_len
);


#endif	/* PHP_WMMPPC_H */
