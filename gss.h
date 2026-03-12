#if defined(OSX_HAS_GSS_FRAMEWORK)
#include <GSS/gssapi.h>
#if defined(__has_include)
#if __has_include(<GSS/gssapi_ext.h>)
#include <GSS/gssapi_ext.h>
#endif
#if __has_include(<GSS/gssapi_krb5.h>)
#include <GSS/gssapi_krb5.h>
#endif
#endif
#define IS_HEIMDAL 1

#else
#include <stddef.h>
#include <stdlib.h>
#include <gssapi/gssapi.h>

// Heimdal has defined HEIMDAL_DEPRECATED since 2010.  We use the presence
// of this to detect whether Heimdal is in use.  Note this could break in
// the future if the developers change the visibility of this define.
// FreeBSD defines GSSAPI_DEPRECATED_FUNCTION
#if defined(HEIMDAL_DEPRECATED) || defined(GSSAPI_DEPRECATED_FUNCTION)
    #define IS_HEIMDAL 1
#else
    #define IS_HEIMDAL 0
#endif


// Assume for now that if its not Heimdal then it must be MIT..
// this means that Openvision/Cybersafe etc will probably not work
// If anyone is using other GSSAPI libraries then we can add
// checks for those here..
#if IS_HEIMDAL == 0
// load MIT extensions if not on Heimdal
#if defined(__has_include)
#if __has_include(<gssapi/gssapi_ext.h>)
#include <gssapi/gssapi_ext.h>
#elif __has_include(<GSS/gssapi_ext.h>)
#include <GSS/gssapi_ext.h>
#endif
#if __has_include(<gssapi/gssapi_krb5.h>)
#include <gssapi/gssapi_krb5.h>
#elif __has_include(<GSS/gssapi_krb5.h>)
#include <GSS/gssapi_krb5.h>
#endif
#else
#include <gssapi/gssapi_ext.h>
#include <gssapi/gssapi_krb5.h>
#endif
#endif

#endif

#if ! defined(GSS_C_NO_BUFFER_SET)
typedef struct gss_buffer_set_desc_struct {
    size_t count;
    gss_buffer_desc *elements;
} gss_buffer_set_desc, *gss_buffer_set_t;

#define GSS_C_NO_BUFFER_SET ((gss_buffer_set_t) 0)
#endif

extern gss_buffer_desc gss_empty_buffer;
extern int has_channel_bound();
extern int is_mac_framework();
