/* netqueue extension for PHP */

#ifndef PHP_NETQUEUE_H
# define PHP_NETQUEUE_H

extern zend_module_entry netqueue_module_entry;
# define phpext_netqueue_ptr &netqueue_module_entry

# define PHP_NETQUEUE_VERSION "0.1.0"

# if defined(ZTS) && defined(COMPILE_DL_NETQUEUE)
ZEND_TSRMLS_CACHE_EXTERN()
# endif

#endif	/* PHP_NETQUEUE_H */
