
/*
 * Copyright (C) 2013 dcshi. All rights reserved.
 * Copyright (C) Hanada
 */


#ifndef _NGX_HTTP_QRCODE_UTILS_H_INCLUDED_
#define _NGX_HTTP_QRCODE_UTILS_H_INCLUDED_


#include <ngx_config.h>
#include <ngx_core.h>
#include <ngx_http.h>
#include "ngx_http_qrcode_module.h"


ngx_int_t ngx_http_qrcode_options(ngx_http_request_t *r,
    ngx_http_qrcode_loc_conf_t *conf, ngx_http_qrcode_options_t *opts);


#endif /* _NGX_HTTP_QRCODE_UTILS_H_INCLUDED_ */
