/* netqueue extension for PHP */

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

extern "C" {
#include "php.h"
#include "ext/standard/info.h"
#include "php_netqueue.h"
}
#include "classes/PacketQueue.h"

PHP_MINFO_FUNCTION(netqueue)
{
	php_info_print_table_start();
	php_info_print_table_header(2, "netqueue support", "enabled");
	php_info_print_table_row(2, "Version", PHP_NETQUEUE_VERSION);
	php_info_print_table_end();
}

PHP_RINIT_FUNCTION(netqueue)
{
#if defined(ZTS) && defined(COMPILE_DL_NETQUEUE)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif

	return SUCCESS;
}

PHP_MINIT_FUNCTION(netqueue)
{
	init_class_PacketQueue();

	return SUCCESS;
}

zend_module_entry netqueue_module_entry = {
	STANDARD_MODULE_HEADER,
	"netqueue",
	NULL, /* functions */
	PHP_MINIT(netqueue),
	NULL, /* MSHUTDOWN */
	PHP_RINIT(netqueue),
	NULL, /* RSHUTDOWN */
	PHP_MINFO(netqueue),
	PHP_NETQUEUE_VERSION,
	STANDARD_MODULE_PROPERTIES
};

#ifdef COMPILE_DL_NETQUEUE
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(netqueue)
#endif
