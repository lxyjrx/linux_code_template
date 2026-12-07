AC_PREREQ([2.71])
AC_INIT([TEST1], [1.0], [357341344@qq.com])
AM_INIT_AUTOMAKE([foreign -Wall -Werror])
AC_CONFIG_HEADERS([config.h])
AC_CONFIG_MACRO_DIRS([include])

# Checks for programs.
AC_PROG_CC
AM_PROG_CC_C_O

AM_PROG_AR
LT_INIT

# Checks for libraries.
# FIXME: Replace 'main' with a function in '-lsum':
AC_CHECK_LIB([floatsum], [float_sum])
AC_CHECK_LIB([intsum], [int_sum])

# Checks for header files.

# Checks for typedefs, structures, and compiler characteristics.

# Checks for library functions.

AC_CONFIG_FILES([Makefile
                 lib/Makefile
                 src/Makefile])
AC_OUTPUT
