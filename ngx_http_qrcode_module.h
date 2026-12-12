
/*
 * Copyright (C) 2013 dcshi. All rights reserved.
 * Copyright (C) Hanada
 */


#ifndef _NGX_HTTP_QRCODE_MODULE_H_INCLUDED_
#define _NGX_HTTP_QRCODE_MODULE_H_INCLUDED_


#include <ngx_config.h>
#include <ngx_core.h>
#include <ngx_http.h>


typedef enum {
    NGX_HTTP_QRCODE_FG_COLOR,
    NGX_HTTP_QRCODE_BG_COLOR,
    NGX_HTTP_QRCODE_LEVEL,
    NGX_HTTP_QRCODE_HINT,
    NGX_HTTP_QRCODE_SIZE,
    NGX_HTTP_QRCODE_MARGIN,
    NGX_HTTP_QRCODE_VERSION,
    NGX_HTTP_QRCODE_CASESENSITIVE,
    NGX_HTTP_QRCODE_TXT,
    NGX_HTTP_QRCODE_CP,
    NGX_HTTP_QRCODE_PARAMS
} ngx_http_qrcode_param_e;


typedef struct {
    ngx_http_complex_value_t   value;
    ngx_flag_t                 unescape;
} ngx_http_qrcode_param_t;


typedef struct {
#if (NGX_EXPR)
    ngx_array_t               *params[NGX_HTTP_QRCODE_PARAMS];
#else
    ngx_http_qrcode_param_t   *params[NGX_HTTP_QRCODE_PARAMS];
#endif
} ngx_http_qrcode_loc_conf_t;


typedef struct {
    ngx_int_t                  fg_color[3];
    ngx_int_t                  bg_color[3];
    ngx_int_t                  level;
    ngx_int_t                  hint;
    ngx_int_t                  size;
    ngx_int_t                  margin;
    ngx_int_t                  version;
    ngx_int_t                  casesensitive;
    ngx_str_t                  txt;
    ngx_str_t                  cp;
} ngx_http_qrcode_options_t;


#endif /* _NGX_HTTP_QRCODE_MODULE_H_INCLUDED_ */
