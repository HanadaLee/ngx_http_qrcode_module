
/*
 * Copyright (C) 2013 dcshi. All rights reserved.
 * Copyright (C) Hanada
 */


#include <ngx_config.h>
#include <ngx_core.h>
#include <ngx_http.h>

#if (NGX_EXPR)
#include <ngx_http_expr_module.h>
#endif

#include <qrencode.h>
#include "ngx_http_qrcode_utils.h"


static ngx_int_t ngx_http_qrcode_color(ngx_str_t *value, ngx_int_t *color);


static ngx_int_t
ngx_http_qrcode_color(ngx_str_t *value, ngx_int_t *color)
{
    ngx_uint_t  i;

    if (value->len != 6) {
        return NGX_ERROR;
    }

    for (i = 0; i < 3; i++) {
        color[i] = ngx_hextoi(value->data + i * 2, 2);
        if (color[i] == NGX_ERROR) {
            return NGX_ERROR;
        }
    }

    return NGX_OK;
}


ngx_int_t
ngx_http_qrcode_options(ngx_http_request_t *r, ngx_http_qrcode_loc_conf_t *conf,
    ngx_http_qrcode_options_t *opts)
{
    u_char                   *p, *src;
    ngx_str_t                 value;
    ngx_int_t                 n;
    ngx_uint_t                i;
    ngx_http_qrcode_param_t  *param;

    ngx_memzero(opts, sizeof(ngx_http_qrcode_options_t));

    opts->bg_color[0] = 255;
    opts->bg_color[1] = 255;
    opts->bg_color[2] = 255;
    opts->level = QR_ECLEVEL_L;
    opts->hint = QR_MODE_8;
    opts->size = 4;
    opts->margin = 4;
    opts->version = 1;

    for (i = 0; i < NGX_HTTP_QRCODE_PARAMS; i++) {
#if (NGX_EXPR)
        param = ngx_http_get_expr_ptr_value(r, conf->params[i]);
#else
        param = conf->params[i];
#endif
        if (param == NULL) {
            continue;
        }

        if (ngx_http_complex_value(r, &param->value, &value) != NGX_OK) {
            return NGX_ERROR;
        }

        switch (i) {

        case NGX_HTTP_QRCODE_FG_COLOR:
            if (ngx_http_qrcode_color(&value, opts->fg_color) != NGX_OK) {
                return NGX_ERROR;
            }
            continue;

        case NGX_HTTP_QRCODE_BG_COLOR:
            if (ngx_http_qrcode_color(&value, opts->bg_color) != NGX_OK) {
                return NGX_ERROR;
            }
            continue;

        case NGX_HTTP_QRCODE_TXT:
            if (param->unescape) {
                src = value.data;
                p = ngx_pnalloc(r->pool, value.len + 1);
                if (p == NULL) {
                    return NGX_ERROR;
                }

                opts->txt.data = p;
                ngx_unescape_uri(&p, &src, value.len, 0);
                *p = '\0';
                opts->txt.len = p - opts->txt.data;

            } else {
                opts->txt = value;
            }
            continue;

        case NGX_HTTP_QRCODE_CP:
            opts->cp = value;
            continue;
        }

        n = ngx_atoi(value.data, value.len);
        if (n == NGX_ERROR || n > INT_MAX) {
            return NGX_ERROR;
        }

        switch (i) {

        case NGX_HTTP_QRCODE_LEVEL:
            if (n > 3) {
                return NGX_ERROR;
            }
            opts->level = n;
            break;

        case NGX_HTTP_QRCODE_HINT:
            opts->hint = n;
            break;

        case NGX_HTTP_QRCODE_SIZE:
            opts->size = n;
            break;

        case NGX_HTTP_QRCODE_MARGIN:
            opts->margin = n;
            break;

        case NGX_HTTP_QRCODE_VERSION:
            if (n > 10) {
                return NGX_ERROR;
            }
            opts->version = n;
            break;

        case NGX_HTTP_QRCODE_CASESENSITIVE:
            if (n > 1) {
                return NGX_ERROR;
            }
            opts->casesensitive = n;
            break;
        }
    }

    return opts->txt.len ? NGX_OK : NGX_ERROR;
}
