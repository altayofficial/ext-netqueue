PHP_ARG_ENABLE([netqueue],
  [whether to enable netqueue support],
  [AS_HELP_STRING([--enable-netqueue],
    [Enable netqueue support])],
  [no])

if test "$PHP_NETQUEUE" != "no"; then
  PHP_REQUIRE_CXX()

  dnl the 6th parameter here is required for C++ shared extensions
  PHP_NEW_EXTENSION(netqueue, netqueue.cpp classes/PacketQueue.cpp, $ext_shared,,-std=c++20 -Wall -Werror, yes)
  PHP_ADD_BUILD_DIR($ext_builddir/classes, 1)
fi
