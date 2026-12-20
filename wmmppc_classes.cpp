/* wmmppc extension for PHP: Octets / OctetStream PHP classes */

#include <cstddef>
#include <new>
#include <stdexcept>
#include <string>

extern "C" {
#include "php.h"
#include "zend_exceptions.h"
#include "zend_objects.h"
}

#include "octets.h"
#include "octetstream.h"

/* PHP 8.4 / 8.5 的 Zend 头文件中自带 XtOffsetOf，
 * 8.6 起该宏被移除，这里补一个等价定义，保证同一份源码三个版本都能编译。 */
#ifndef XtOffsetOf
# define XtOffsetOf(s_type, field) offsetof(s_type, field)
#endif

/* zend_object_handlers::offset 在 PHP 8.5 及以前是 int，8.6 起改为 size_t，
 * 统一按字段自身类型转换，避免 MSVC 的截断 / 有符号告警。 */
typedef decltype(zend_object_handlers::offset) wmmppc_handlers_offset_t;

static zend_class_entry *octets_ce = NULL;
static zend_class_entry *octetstream_ce = NULL;

static zend_object_handlers octets_handlers;
static zend_object_handlers octetstream_handlers;

/* 两个结构体布局必须完全一致（指针 + 末尾的 zend_object），
 * 这样 OctetStream 继承 Octets 之后，父类方法依然能定位到同一个 GNET::Octets 基类子对象。 */
typedef struct {
	GNET::Octets *base;
	zend_object std;
} octets_object;

typedef struct {
	GNET::Octets *base; /* 实际指向 GNET::OctetStream */
	zend_object std;
} octetstream_object;

static octets_object *octets_from_obj(zend_object *obj)
{
	return (octets_object *)((char *)obj - XtOffsetOf(octets_object, std));
}

static octetstream_object *octetstream_from_obj(zend_object *obj)
{
	return (octetstream_object *)((char *)obj - XtOffsetOf(octetstream_object, std));
}

static GNET::Octets *octets_of(zend_object *obj)
{
	return octets_from_obj(obj)->base;
}

static GNET::OctetStream *octetstream_of(zend_object *obj)
{
	return static_cast<GNET::OctetStream *>(octetstream_from_obj(obj)->base);
}

static zend_object *octets_create_object(zend_class_entry *ce)
{
	octets_object *obj = (octets_object *)zend_object_alloc(sizeof(octets_object), ce);

	obj->base = new (std::nothrow) GNET::Octets();
	if (obj->base == NULL) {
		zend_error_noreturn(E_ERROR, "Failed to allocate Octets");
	}

	zend_object_std_init(&obj->std, ce);
	object_properties_init(&obj->std, ce);
	obj->std.handlers = &octets_handlers;

	return &obj->std;
}

static zend_object *octetstream_create_object(zend_class_entry *ce)
{
	octetstream_object *obj = (octetstream_object *)zend_object_alloc(sizeof(octetstream_object), ce);

	obj->base = new (std::nothrow) GNET::OctetStream();
	if (obj->base == NULL) {
		zend_error_noreturn(E_ERROR, "Failed to allocate OctetStream");
	}

	zend_object_std_init(&obj->std, ce);
	object_properties_init(&obj->std, ce);
	obj->std.handlers = &octetstream_handlers;

	return &obj->std;
}

static void octets_free_obj(zend_object *object)
{
	octets_object *obj = octets_from_obj(object);

	delete obj->base;
	obj->base = NULL;

	zend_object_std_dtor(&obj->std);
}

static void octetstream_free_obj(zend_object *object)
{
	octetstream_object *obj = octetstream_from_obj(object);

	delete obj->base;
	obj->base = NULL;

	zend_object_std_dtor(&obj->std);
}

static zend_object *octets_clone_obj(zend_object *old_obj)
{
	zend_object *new_obj = old_obj->ce->create_object(old_obj->ce);

	zend_objects_clone_members(new_obj, old_obj);
	*octets_of(new_obj) = *octets_of(old_obj);

	return new_obj;
}

static zend_object *octetstream_clone_obj(zend_object *old_obj)
{
	zend_object *new_obj = old_obj->ce->create_object(old_obj->ce);

	zend_objects_clone_members(new_obj, old_obj);
	*octetstream_of(new_obj) = *octetstream_of(old_obj);

	return new_obj;
}

static std::string octets_to_string(const GNET::Octets &o)
{
	return std::string((const char *)o.begin(), o.size());
}

/* 把 C++ 侧异常统一转换为 PHP 异常 */
#define WMMPPC_TRY try {
#define WMMPPC_CATCH \
	} catch (const std::out_of_range &e) { \
		zend_throw_exception(zend_ce_value_error, e.what(), 0); \
		RETURN_THROWS(); \
	} catch (const std::exception &e) { \
		zend_throw_error(NULL, "%s", e.what()); \
		RETURN_THROWS(); \
	} catch (...) { \
		zend_throw_error(NULL, "Octets operation failed"); \
		RETURN_THROWS(); \
	}

extern "C" {
#include "wmmppc_arginfo.h"
}

extern "C" {

/* {{{ Octets */

PHP_METHOD(Octets, __construct)
{
	zend_string *data = NULL;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(data)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		GNET::Octets *o = octets_of(Z_OBJ_P(ZEND_THIS));
		if (data != NULL) {
			o->replace(ZSTR_VAL(data), ZSTR_LEN(data));
		} else {
			o->clear();
		}
	WMMPPC_CATCH
}
/* }}} */

PHP_METHOD(Octets, size)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long)octets_of(Z_OBJ_P(ZEND_THIS))->size());
}

PHP_METHOD(Octets, capacity)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long)octets_of(Z_OBJ_P(ZEND_THIS))->capacity());
}

PHP_METHOD(Octets, isEmpty)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(octets_of(Z_OBJ_P(ZEND_THIS))->size() == 0);
}

PHP_METHOD(Octets, reserve)
{
	zend_long size;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(size)
	ZEND_PARSE_PARAMETERS_END();

	if (size < 0) {
		zend_argument_value_error(1, "must be greater than or equal to 0");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		octets_of(Z_OBJ_P(ZEND_THIS))->reserve((size_t)size);
	WMMPPC_CATCH
}

PHP_METHOD(Octets, resize)
{
	zend_long size;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(size)
	ZEND_PARSE_PARAMETERS_END();

	if (size < 0) {
		zend_argument_value_error(1, "must be greater than or equal to 0");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		GNET::Octets *o = octets_of(Z_OBJ_P(ZEND_THIS));
		size_t old_size = o->size();

		o->resize((size_t)size);
		if ((size_t)size > old_size) {
			memset((char *)o->begin() + old_size, 0, (size_t)size - old_size);
		}
	WMMPPC_CATCH
}

PHP_METHOD(Octets, clear)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		octets_of(Z_OBJ_P(ZEND_THIS))->clear();
	WMMPPC_CATCH
}

PHP_METHOD(Octets, replace)
{
	zend_string *data;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(data)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		octets_of(Z_OBJ_P(ZEND_THIS))->replace(ZSTR_VAL(data), ZSTR_LEN(data));
	WMMPPC_CATCH
}

PHP_METHOD(Octets, append)
{
	zend_string *data;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(data)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		GNET::Octets *o = octets_of(Z_OBJ_P(ZEND_THIS));
		void *base = o->begin();

		o->insert((char *)base + o->size(), ZSTR_VAL(data), ZSTR_LEN(data));
	WMMPPC_CATCH
}

PHP_METHOD(Octets, insert)
{
	zend_long position;
	zend_string *data;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(position)
		Z_PARAM_STR(data)
	ZEND_PARSE_PARAMETERS_END();

	GNET::Octets *o = octets_of(Z_OBJ_P(ZEND_THIS));

	if (position < 0 || (size_t)position > o->size()) {
		zend_argument_value_error(1, "must be between 0 and the buffer size");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		void *base = o->begin();

		o->insert((char *)base + position, ZSTR_VAL(data), ZSTR_LEN(data));
	WMMPPC_CATCH
}

PHP_METHOD(Octets, erase)
{
	zend_long position;
	zend_long length;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(position)
		Z_PARAM_LONG(length)
	ZEND_PARSE_PARAMETERS_END();

	GNET::Octets *o = octets_of(Z_OBJ_P(ZEND_THIS));

	if (position < 0 || length < 0 || (size_t)position > o->size()
			|| (size_t)length > o->size() - (size_t)position) {
		zend_argument_value_error(1, "position and length must describe a valid range");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		o->erase((size_t)position, (size_t)length);
	WMMPPC_CATCH
}

PHP_METHOD(Octets, toString)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		std::string s = octets_to_string(*octets_of(Z_OBJ_P(ZEND_THIS)));
		RETURN_STRINGL(s.data(), s.size());
	WMMPPC_CATCH
}

PHP_METHOD(Octets, toHexString)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		std::string hex = octets_of(Z_OBJ_P(ZEND_THIS))->toHexString();
		RETURN_STRINGL(hex.data(), hex.size());
	WMMPPC_CATCH
}

PHP_METHOD(Octets, equals)
{
	zend_object *other;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(other, octets_ce)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(*octets_of(Z_OBJ_P(ZEND_THIS)) == *octets_of(other));
}

/* }}} */

/* {{{ OctetStream */

PHP_METHOD(OctetStream, __construct)
{
	zend_string *data = NULL;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(data)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		GNET::OctetStream *s = octetstream_of(Z_OBJ_P(ZEND_THIS));

		s->clear();
		if (data != NULL) {
			s->replace(ZSTR_VAL(data), ZSTR_LEN(data));
		}
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, clear)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		octetstream_of(Z_OBJ_P(ZEND_THIS))->clear();
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, tell)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long)octetstream_of(Z_OBJ_P(ZEND_THIS))->tell());
}

PHP_METHOD(OctetStream, seek)
{
	zend_long position;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();

	GNET::OctetStream *s = octetstream_of(Z_OBJ_P(ZEND_THIS));

	if (position < 0 || (size_t)position > s->size()) {
		zend_argument_value_error(1, "must be between 0 and the stream size");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		s->seek((size_t)position);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, rewind)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		octetstream_of(Z_OBJ_P(ZEND_THIS))->rewind();
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, eof)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(octetstream_of(Z_OBJ_P(ZEND_THIS))->eof());
}

PHP_METHOD(OctetStream, push_byte)
{
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		octetstream_of(Z_OBJ_P(ZEND_THIS))->push_byte((unsigned char)value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, push_int16)
{
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		octetstream_of(Z_OBJ_P(ZEND_THIS))->push_int16((unsigned short)value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, push_int32)
{
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		octetstream_of(Z_OBJ_P(ZEND_THIS))->push_int32((unsigned int)value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, push_int64)
{
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		octetstream_of(Z_OBJ_P(ZEND_THIS))->push_int64((uint64_t)value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, push_float)
{
	double value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		octetstream_of(Z_OBJ_P(ZEND_THIS))->push_float((float)value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, push_double)
{
	double value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		octetstream_of(Z_OBJ_P(ZEND_THIS))->push_double(value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, push_string)
{
	zend_string *value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		octetstream_of(Z_OBJ_P(ZEND_THIS))->push_string(std::string(ZSTR_VAL(value), ZSTR_LEN(value)));
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, push_octets)
{
	zend_object *value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(value, octets_ce)
	ZEND_PARSE_PARAMETERS_END();

	WMMPPC_TRY
		octetstream_of(Z_OBJ_P(ZEND_THIS))->push_octets(*octets_of(value));
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, insert_byte)
{
	zend_long position;
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(position)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	GNET::OctetStream *s = octetstream_of(Z_OBJ_P(ZEND_THIS));

	if (position < 0 || (size_t)position > s->size()) {
		zend_argument_value_error(1, "must be between 0 and the stream size");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		s->insert_byte((size_t)position, (unsigned char)value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, insert_int16)
{
	zend_long position;
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(position)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	GNET::OctetStream *s = octetstream_of(Z_OBJ_P(ZEND_THIS));

	if (position < 0 || (size_t)position > s->size()) {
		zend_argument_value_error(1, "must be between 0 and the stream size");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		s->insert_int16((size_t)position, (unsigned short)value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, insert_int32)
{
	zend_long position;
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(position)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	GNET::OctetStream *s = octetstream_of(Z_OBJ_P(ZEND_THIS));

	if (position < 0 || (size_t)position > s->size()) {
		zend_argument_value_error(1, "must be between 0 and the stream size");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		s->insert_int32((size_t)position, (unsigned int)value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, insert_int64)
{
	zend_long position;
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(position)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	GNET::OctetStream *s = octetstream_of(Z_OBJ_P(ZEND_THIS));

	if (position < 0 || (size_t)position > s->size()) {
		zend_argument_value_error(1, "must be between 0 and the stream size");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		s->insert_int64((size_t)position, (uint64_t)value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, insert_float)
{
	zend_long position;
	double value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(position)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();

	GNET::OctetStream *s = octetstream_of(Z_OBJ_P(ZEND_THIS));

	if (position < 0 || (size_t)position > s->size()) {
		zend_argument_value_error(1, "must be between 0 and the stream size");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		s->insert_float((size_t)position, (float)value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, insert_double)
{
	zend_long position;
	double value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(position)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();

	GNET::OctetStream *s = octetstream_of(Z_OBJ_P(ZEND_THIS));

	if (position < 0 || (size_t)position > s->size()) {
		zend_argument_value_error(1, "must be between 0 and the stream size");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		s->insert_double((size_t)position, value);
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, insert_string)
{
	zend_long position;
	zend_string *value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(position)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();

	GNET::OctetStream *s = octetstream_of(Z_OBJ_P(ZEND_THIS));

	if (position < 0 || (size_t)position > s->size()) {
		zend_argument_value_error(1, "must be between 0 and the stream size");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		s->insert_string((size_t)position, std::string(ZSTR_VAL(value), ZSTR_LEN(value)));
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, insert_octets)
{
	zend_long position;
	zend_object *value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(position)
		Z_PARAM_OBJ_OF_CLASS(value, octets_ce)
	ZEND_PARSE_PARAMETERS_END();

	GNET::OctetStream *s = octetstream_of(Z_OBJ_P(ZEND_THIS));

	if (position < 0 || (size_t)position > s->size()) {
		zend_argument_value_error(1, "must be between 0 and the stream size");
		RETURN_THROWS();
	}

	WMMPPC_TRY
		s->insert_octets((size_t)position, *octets_of(value));
		RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, get_byte)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		RETURN_LONG((zend_long)octetstream_of(Z_OBJ_P(ZEND_THIS))->get_byte());
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, get_int16)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		RETURN_LONG((zend_long)octetstream_of(Z_OBJ_P(ZEND_THIS))->get_int16());
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, get_int32)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		RETURN_LONG((zend_long)octetstream_of(Z_OBJ_P(ZEND_THIS))->get_int32());
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, get_int64)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		RETURN_LONG((zend_long)octetstream_of(Z_OBJ_P(ZEND_THIS))->get_int64());
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, get_float)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		RETURN_DOUBLE((double)octetstream_of(Z_OBJ_P(ZEND_THIS))->get_float());
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, get_double)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		RETURN_DOUBLE(octetstream_of(Z_OBJ_P(ZEND_THIS))->get_double());
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, get_string)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		std::string s = octetstream_of(Z_OBJ_P(ZEND_THIS))->get_string();
		RETURN_STRINGL(s.data(), s.size());
	WMMPPC_CATCH
}

PHP_METHOD(OctetStream, get_octets)
{
	ZEND_PARSE_PARAMETERS_NONE();

	WMMPPC_TRY
		GNET::Octets o = octetstream_of(Z_OBJ_P(ZEND_THIS))->get_octets();

		object_init_ex(return_value, octets_ce);
		*octets_of(Z_OBJ_P(return_value)) = o;
	WMMPPC_CATCH
}

/* }}} */

static void wmmppc_register_classes(void)
{
	octets_ce = register_class_Octets();
	octetstream_ce = register_class_OctetStream(octets_ce);

	memcpy(&octets_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	octets_handlers.offset = static_cast<wmmppc_handlers_offset_t>(XtOffsetOf(octets_object, std));
	octets_handlers.free_obj = octets_free_obj;
	octets_handlers.clone_obj = octets_clone_obj;

	memcpy(&octetstream_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	octetstream_handlers.offset = static_cast<wmmppc_handlers_offset_t>(XtOffsetOf(octetstream_object, std));
	octetstream_handlers.free_obj = octetstream_free_obj;
	octetstream_handlers.clone_obj = octetstream_clone_obj;

	octets_ce->default_object_handlers = &octets_handlers;
	octets_ce->create_object = octets_create_object;

	octetstream_ce->default_object_handlers = &octetstream_handlers;
	octetstream_ce->create_object = octetstream_create_object;
}

PHP_MINIT_FUNCTION(wmmppc)
{
	wmmppc_register_classes();

	return SUCCESS;
}

}
