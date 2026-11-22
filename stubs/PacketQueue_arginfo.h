/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 9c984ee05af74ea18f37cfedd777580d5e98aa24 */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_altay_netqueue_PacketQueue___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_altay_netqueue_PacketQueue_add, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, packet, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_altay_netqueue_PacketQueue_addToAll, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, queues, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, packets, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_altay_netqueue_PacketQueue_count, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_altay_netqueue_PacketQueue_getByteLength arginfo_class_altay_netqueue_PacketQueue_count

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_altay_netqueue_PacketQueue_take, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_altay_netqueue_PacketQueue_clear, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_METHOD(altay_netqueue_PacketQueue, __construct);
ZEND_METHOD(altay_netqueue_PacketQueue, add);
ZEND_METHOD(altay_netqueue_PacketQueue, addToAll);
ZEND_METHOD(altay_netqueue_PacketQueue, count);
ZEND_METHOD(altay_netqueue_PacketQueue, getByteLength);
ZEND_METHOD(altay_netqueue_PacketQueue, take);
ZEND_METHOD(altay_netqueue_PacketQueue, clear);

static const zend_function_entry class_altay_netqueue_PacketQueue_methods[] = {
	ZEND_ME(altay_netqueue_PacketQueue, __construct, arginfo_class_altay_netqueue_PacketQueue___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(altay_netqueue_PacketQueue, add, arginfo_class_altay_netqueue_PacketQueue_add, ZEND_ACC_PUBLIC)
	ZEND_ME(altay_netqueue_PacketQueue, addToAll, arginfo_class_altay_netqueue_PacketQueue_addToAll, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(altay_netqueue_PacketQueue, count, arginfo_class_altay_netqueue_PacketQueue_count, ZEND_ACC_PUBLIC)
	ZEND_ME(altay_netqueue_PacketQueue, getByteLength, arginfo_class_altay_netqueue_PacketQueue_getByteLength, ZEND_ACC_PUBLIC)
	ZEND_ME(altay_netqueue_PacketQueue, take, arginfo_class_altay_netqueue_PacketQueue_take, ZEND_ACC_PUBLIC)
	ZEND_ME(altay_netqueue_PacketQueue, clear, arginfo_class_altay_netqueue_PacketQueue_clear, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_altay_netqueue_PacketQueue(zend_class_entry *class_entry_Countable)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "altay\\netqueue", "PacketQueue", class_altay_netqueue_PacketQueue_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_Countable);

	return class_entry;
}
