#include <cstdint>

extern "C" {
#include "php.h"
#include "zend_exceptions.h"
#include "zend_interfaces.h"
#include "zend_smart_str.h"
#include "../stubs/PacketQueue_arginfo.h"
}
#include "PacketQueue.h"
#include "../ZendUtil.h"

typedef struct _packet_queue_obj {
	smart_str buffer;
	zend_long count;
	zend_object std;
} packet_queue_obj;

static zend_class_entry* packet_queue_ce;
static zend_object_handlers packet_queue_handlers;

static inline packet_queue_obj* fetch_queue(zend_object* object) {
	return fetch_from_zend_object<packet_queue_obj>(object);
}

//unsigned varint, same as VarInt::writeUnsignedInt(), so at most 5 bytes for a 32 bit length
static inline void append_length(smart_str* buffer, uint32_t length) {
	char bytes[5];
	size_t used = 0;
	while (length >= 0x80) {
		bytes[used++] = (char)((length & 0x7f) | 0x80);
		length >>= 7;
	}
	bytes[used++] = (char)length;
	smart_str_appendl(buffer, bytes, used);
}

static inline bool check_packet_length(const zend_string* packet) {
	//the batch format can't describe anything longer, and nothing that big would ever reach the client anyway
	if (UNEXPECTED(ZSTR_LEN(packet) > UINT32_MAX)) {
		zend_value_error("Packet length must not exceed %u bytes", UINT32_MAX);
		return false;
	}
	return true;
}

static zend_object* packet_queue_new(zend_class_entry* ce) {
	auto object = alloc_custom_zend_object<packet_queue_obj>(ce, &packet_queue_handlers);
	object->buffer = {};
	object->count = 0;
	return &object->std;
}

static zend_object* packet_queue_clone(zend_object* object) {
	auto old_object = fetch_queue(object);
	auto new_object = fetch_queue(packet_queue_new(object->ce));

	if (old_object->buffer.s != nullptr) {
		smart_str_append_smart_str(&new_object->buffer, &old_object->buffer);
	}
	new_object->count = old_object->count;

	zend_objects_clone_members(&new_object->std, &old_object->std);
	return &new_object->std;
}

static void packet_queue_free(zend_object* std) {
	auto object = fetch_queue(std);
	smart_str_free(&object->buffer);
	zend_object_std_dtor(std);
}

//PHP 8.1 still declares this handler as returning int
#if PHP_VERSION_ID >= 80200
static zend_result packet_queue_count_elements(zend_object* std, zend_long* count) {
#else
static int packet_queue_count_elements(zend_object* std, zend_long* count) {
#endif
	*count = fetch_queue(std)->count;
	return SUCCESS;
}

#define PACKET_QUEUE_THIS() fetch_queue(Z_OBJ_P(ZEND_THIS))

ZEND_METHOD(altay_netqueue_PacketQueue, __construct) {
	ZEND_PARSE_PARAMETERS_NONE();
}

ZEND_METHOD(altay_netqueue_PacketQueue, add) {
	zend_string* packet;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(packet)
	ZEND_PARSE_PARAMETERS_END();

	if (!check_packet_length(packet)) {
		return;
	}

	auto object = PACKET_QUEUE_THIS();
	append_length(&object->buffer, (uint32_t)ZSTR_LEN(packet));
	smart_str_append(&object->buffer, packet);
	object->count++;
}

ZEND_METHOD(altay_netqueue_PacketQueue, addToAll) {
	HashTable* queues;
	HashTable* packets;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ARRAY_HT(queues)
		Z_PARAM_ARRAY_HT(packets)
	ZEND_PARSE_PARAMETERS_END();

	//everything gets checked before anything is written, so a bad element can't leave half the queues updated
	zval* element;
	ZEND_HASH_FOREACH_VAL(queues, element) {
		ZVAL_DEREF(element);
		if (Z_TYPE_P(element) != IS_OBJECT || Z_OBJCE_P(element) != packet_queue_ce) {
			zend_argument_type_error(1, "must be an array of %s, %s given in the array", ZSTR_VAL(packet_queue_ce->name), zend_zval_type_name(element));
			RETURN_THROWS();
		}
	} ZEND_HASH_FOREACH_END();

	ZEND_HASH_FOREACH_VAL(packets, element) {
		ZVAL_DEREF(element);
		if (Z_TYPE_P(element) != IS_STRING) {
			zend_argument_type_error(2, "must be an array of string, %s given in the array", zend_zval_type_name(element));
			RETURN_THROWS();
		}
		if (!check_packet_length(Z_STR_P(element))) {
			RETURN_THROWS();
		}
	} ZEND_HASH_FOREACH_END();

	uint32_t packetCount = zend_hash_num_elements(packets);
	if (packetCount == 0 || zend_hash_num_elements(queues) == 0) {
		return;
	}

	smart_str prefixed = {};
	ZEND_HASH_FOREACH_VAL(packets, element) {
		ZVAL_DEREF(element);
		append_length(&prefixed, (uint32_t)Z_STRLEN_P(element));
		smart_str_append(&prefixed, Z_STR_P(element));
	} ZEND_HASH_FOREACH_END();

	ZEND_HASH_FOREACH_VAL(queues, element) {
		ZVAL_DEREF(element);
		auto object = fetch_queue(Z_OBJ_P(element));
		smart_str_appendl(&object->buffer, ZSTR_VAL(prefixed.s), ZSTR_LEN(prefixed.s));
		object->count += packetCount;
	} ZEND_HASH_FOREACH_END();

	smart_str_free(&prefixed);
}

ZEND_METHOD(altay_netqueue_PacketQueue, count) {
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(PACKET_QUEUE_THIS()->count);
}

ZEND_METHOD(altay_netqueue_PacketQueue, getByteLength) {
	ZEND_PARSE_PARAMETERS_NONE();

	auto object = PACKET_QUEUE_THIS();
	RETURN_LONG(object->buffer.s != nullptr ? (zend_long)ZSTR_LEN(object->buffer.s) : 0);
}

ZEND_METHOD(altay_netqueue_PacketQueue, take) {
	ZEND_PARSE_PARAMETERS_NONE();

	auto object = PACKET_QUEUE_THIS();
	object->count = 0;
	RETURN_STR(smart_str_extract(&object->buffer));
}

ZEND_METHOD(altay_netqueue_PacketQueue, clear) {
	ZEND_PARSE_PARAMETERS_NONE();

	auto object = PACKET_QUEUE_THIS();
	smart_str_free(&object->buffer);
	object->count = 0;
}

void init_class_PacketQueue(void) {
	packet_queue_ce = register_class_altay_netqueue_PacketQueue(zend_ce_countable);
	packet_queue_ce->create_object = packet_queue_new;

	memcpy(&packet_queue_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	packet_queue_handlers.offset = XtOffsetOf(packet_queue_obj, std);
	packet_queue_handlers.clone_obj = packet_queue_clone;
	packet_queue_handlers.free_obj = packet_queue_free;
	packet_queue_handlers.count_elements = packet_queue_count_elements;
}
