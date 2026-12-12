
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

#include <gd.h>
#include <qrencode.h>
#include "ngx_http_qrcode_utils.h"


static ngx_int_t ngx_http_qrcode_handler(ngx_http_request_t *r);
static void ngx_http_qrcode_cleanup(void *data);
static void *ngx_http_qrcode_create_loc_conf(ngx_conf_t *cf);
static char *ngx_http_qrcode_merge_loc_conf(ngx_conf_t *cf, void *parent,
    void *child);
static char *ngx_http_qrcode_set(ngx_conf_t *cf, ngx_command_t *cmd,
    void *conf);
static char *ngx_http_qrcode_gen(ngx_conf_t *cf, ngx_command_t *cmd,
    void *conf);


static ngx_command_t  ngx_http_qrcode_commands[] = {

    { ngx_string("qrcode_fg_color"),
      NGX_HTTP_MAIN_CONF|NGX_HTTP_SRV_CONF|NGX_HTTP_LOC_CONF
#if (NGX_EXPR)
                        |NGX_HTTP_MAIN_WHEN_CONF|NGX_HTTP_SRV_WHEN_CONF
                        |NGX_HTTP_LOC_WHEN_CONF
#endif
                        |NGX_CONF_TAKE1,
      ngx_http_qrcode_set,
      NGX_HTTP_LOC_CONF_OFFSET,
      NGX_HTTP_QRCODE_FG_COLOR,
      NULL },

    { ngx_string("qrcode_bg_color"),
      NGX_HTTP_MAIN_CONF|NGX_HTTP_SRV_CONF|NGX_HTTP_LOC_CONF
#if (NGX_EXPR)
                        |NGX_HTTP_MAIN_WHEN_CONF|NGX_HTTP_SRV_WHEN_CONF
                        |NGX_HTTP_LOC_WHEN_CONF
#endif
                        |NGX_CONF_TAKE1,
      ngx_http_qrcode_set,
      NGX_HTTP_LOC_CONF_OFFSET,
      NGX_HTTP_QRCODE_BG_COLOR,
      NULL },

    { ngx_string("qrcode_level"),
      NGX_HTTP_MAIN_CONF|NGX_HTTP_SRV_CONF|NGX_HTTP_LOC_CONF
#if (NGX_EXPR)
                        |NGX_HTTP_MAIN_WHEN_CONF|NGX_HTTP_SRV_WHEN_CONF
                        |NGX_HTTP_LOC_WHEN_CONF
#endif
                        |NGX_CONF_TAKE1,
      ngx_http_qrcode_set,
      NGX_HTTP_LOC_CONF_OFFSET,
      NGX_HTTP_QRCODE_LEVEL,
      NULL },

    { ngx_string("qrcode_hint"),
      NGX_HTTP_MAIN_CONF|NGX_HTTP_SRV_CONF|NGX_HTTP_LOC_CONF
#if (NGX_EXPR)
                        |NGX_HTTP_MAIN_WHEN_CONF|NGX_HTTP_SRV_WHEN_CONF
                        |NGX_HTTP_LOC_WHEN_CONF
#endif
                        |NGX_CONF_TAKE1,
      ngx_http_qrcode_set,
      NGX_HTTP_LOC_CONF_OFFSET,
      NGX_HTTP_QRCODE_HINT,
      NULL },

    { ngx_string("qrcode_size"),
      NGX_HTTP_MAIN_CONF|NGX_HTTP_SRV_CONF|NGX_HTTP_LOC_CONF
#if (NGX_EXPR)
                        |NGX_HTTP_MAIN_WHEN_CONF|NGX_HTTP_SRV_WHEN_CONF
                        |NGX_HTTP_LOC_WHEN_CONF
#endif
                        |NGX_CONF_TAKE1,
      ngx_http_qrcode_set,
      NGX_HTTP_LOC_CONF_OFFSET,
      NGX_HTTP_QRCODE_SIZE,
      NULL },

    { ngx_string("qrcode_margin"),
      NGX_HTTP_MAIN_CONF|NGX_HTTP_SRV_CONF|NGX_HTTP_LOC_CONF
#if (NGX_EXPR)
                        |NGX_HTTP_MAIN_WHEN_CONF|NGX_HTTP_SRV_WHEN_CONF
                        |NGX_HTTP_LOC_WHEN_CONF
#endif
                        |NGX_CONF_TAKE1,
      ngx_http_qrcode_set,
      NGX_HTTP_LOC_CONF_OFFSET,
      NGX_HTTP_QRCODE_MARGIN,
      NULL },

    { ngx_string("qrcode_version"),
      NGX_HTTP_MAIN_CONF|NGX_HTTP_SRV_CONF|NGX_HTTP_LOC_CONF
#if (NGX_EXPR)
                        |NGX_HTTP_MAIN_WHEN_CONF|NGX_HTTP_SRV_WHEN_CONF
                        |NGX_HTTP_LOC_WHEN_CONF
#endif
                        |NGX_CONF_TAKE1,
      ngx_http_qrcode_set,
      NGX_HTTP_LOC_CONF_OFFSET,
      NGX_HTTP_QRCODE_VERSION,
      NULL },

    { ngx_string("qrcode_casesensitive"),
      NGX_HTTP_MAIN_CONF|NGX_HTTP_SRV_CONF|NGX_HTTP_LOC_CONF
#if (NGX_EXPR)
                        |NGX_HTTP_MAIN_WHEN_CONF|NGX_HTTP_SRV_WHEN_CONF
                        |NGX_HTTP_LOC_WHEN_CONF
#endif
                        |NGX_CONF_TAKE1,
      ngx_http_qrcode_set,
      NGX_HTTP_LOC_CONF_OFFSET,
      NGX_HTTP_QRCODE_CASESENSITIVE,
      NULL },

    { ngx_string("qrcode_txt"),
      NGX_HTTP_MAIN_CONF|NGX_HTTP_SRV_CONF|NGX_HTTP_LOC_CONF
#if (NGX_EXPR)
                        |NGX_HTTP_MAIN_WHEN_CONF|NGX_HTTP_SRV_WHEN_CONF
                        |NGX_HTTP_LOC_WHEN_CONF
#endif
                        |NGX_CONF_TAKE1,
      ngx_http_qrcode_set,
      NGX_HTTP_LOC_CONF_OFFSET,
      NGX_HTTP_QRCODE_TXT,
      NULL },

    { ngx_string("qrcode_urlencode_txt"),
      NGX_HTTP_MAIN_CONF|NGX_HTTP_SRV_CONF|NGX_HTTP_LOC_CONF
#if (NGX_EXPR)
                        |NGX_HTTP_MAIN_WHEN_CONF|NGX_HTTP_SRV_WHEN_CONF
                        |NGX_HTTP_LOC_WHEN_CONF
#endif
                        |NGX_CONF_TAKE1,
      ngx_http_qrcode_set,
      NGX_HTTP_LOC_CONF_OFFSET,
      NGX_HTTP_QRCODE_TXT,
      (void *) 1 },

    { ngx_string("qrcode_cp"),
      NGX_HTTP_MAIN_CONF|NGX_HTTP_SRV_CONF|NGX_HTTP_LOC_CONF
#if (NGX_EXPR)
                        |NGX_HTTP_MAIN_WHEN_CONF|NGX_HTTP_SRV_WHEN_CONF
                        |NGX_HTTP_LOC_WHEN_CONF
#endif
                        |NGX_CONF_TAKE1,
      ngx_http_qrcode_set,
      NGX_HTTP_LOC_CONF_OFFSET,
      NGX_HTTP_QRCODE_CP,
      NULL },

    { ngx_string("qrcode_gen"),
      NGX_HTTP_LOC_CONF|NGX_CONF_TAKE1|NGX_CONF_NOARGS,
      ngx_http_qrcode_gen,
      NGX_HTTP_LOC_CONF_OFFSET,
      0,
      NULL },

      ngx_null_command
};


static ngx_http_module_t  ngx_http_qrcode_module_ctx = {
    NULL,                                  /* preconfiguration */
    NULL,                                  /* postconfiguration */

    NULL,                                  /* create main configuration */
    NULL,                                  /* init main configuration */

    NULL,                                  /* create server configuration */
    NULL,                                  /* merge server configuration */

    ngx_http_qrcode_create_loc_conf,       /* create location configuration */
    ngx_http_qrcode_merge_loc_conf         /* merge location configuration */
};


ngx_module_t  ngx_http_qrcode_module = {
    NGX_MODULE_V1,
    &ngx_http_qrcode_module_ctx,           /* module context */
    ngx_http_qrcode_commands,              /* module directives */
    NGX_HTTP_MODULE,                       /* module type */
    NULL,                                  /* init master */
    NULL,                                  /* init module */
    NULL,                                  /* init process */
    NULL,                                  /* init thread */
    NULL,                                  /* exit thread */
    NULL,                                  /* exit process */
    NULL,                                  /* exit master */
    NGX_MODULE_V1_PADDING
};


static void *
ngx_http_qrcode_create_loc_conf(ngx_conf_t *cf)
{
    return ngx_pcalloc(cf->pool, sizeof(ngx_http_qrcode_loc_conf_t));
}


static char *
ngx_http_qrcode_merge_loc_conf(ngx_conf_t *cf, void *parent, void *child)
{
    ngx_http_qrcode_loc_conf_t  *prev = parent;
    ngx_http_qrcode_loc_conf_t  *conf = child;

    ngx_uint_t  i;

    for (i = 0; i < NGX_HTTP_QRCODE_PARAMS; i++) {
        if (conf->params[i] == NULL) {
            conf->params[i] = prev->params[i];
            continue;
        }

#if (NGX_EXPR)
        if (ngx_conf_merge_expr_ptr_value(cf, &conf->params[i],
                                          prev->params[i], NULL)
            != NGX_OK)
        {
            return NGX_CONF_ERROR;
        }
#endif
    }

    return NGX_CONF_OK;
}


static char *
ngx_http_qrcode_set(ngx_conf_t *cf, ngx_command_t *cmd, void *conf)
{
    ngx_http_qrcode_loc_conf_t  *qlcf = conf;

    ngx_str_t                         *value;
    ngx_http_qrcode_param_t           *param;
    ngx_http_compile_complex_value_t   ccv;
#if (NGX_EXPR)
    ngx_array_t                      **values;
    ngx_expr_when_id_t                 id;
    ngx_conf_expr_ptr_ctx_t           *ctx;
#endif

    param = ngx_pcalloc(cf->pool, sizeof(ngx_http_qrcode_param_t));
    if (param == NULL) {
        return NGX_CONF_ERROR;
    }

    value = cf->args->elts;
    param->unescape = (cmd->post != NULL);

    ngx_memzero(&ccv, sizeof(ngx_http_compile_complex_value_t));
    ccv.cf = cf;
    ccv.value = &value[1];
    ccv.complex_value = &param->value;
    ccv.zero = (cmd->offset == NGX_HTTP_QRCODE_TXT && !param->unescape);

    if (ngx_http_compile_complex_value(&ccv) != NGX_OK) {
        return NGX_CONF_ERROR;
    }

#if (NGX_EXPR)
    values = &qlcf->params[cmd->offset];
    if (*values == NULL) {
        *values = ngx_array_create(cf->pool, 1, sizeof(*ctx));
        if (*values == NULL) {
            return NGX_CONF_ERROR;
        }
    }

    id = ngx_expr_get_associated_when_id(cf);
    ctx = ngx_expr_find_ctx(*values, id, sizeof(ngx_conf_expr_ptr_ctx_t),
                            offsetof(ngx_conf_expr_ptr_ctx_t, expr_id));
    if (ctx == NULL) {
        ctx = ngx_array_push(*values);
        if (ctx == NULL) {
            return NGX_CONF_ERROR;
        }

        ctx->expr_id = id;
    }

    ctx->value = param;
#else
    qlcf->params[cmd->offset] = param;
#endif

    return NGX_CONF_OK;
}


static char *
ngx_http_qrcode_gen(ngx_conf_t *cf, ngx_command_t *cmd, void *conf)
{
    ngx_http_core_loc_conf_t  *clcf;

    clcf = ngx_http_conf_get_module_loc_conf(cf, ngx_http_core_module);

    clcf->handler = ngx_http_qrcode_handler;

    return NGX_CONF_OK;
}


static ngx_int_t
ngx_http_qrcode_handler(ngx_http_request_t *r)
{
    int                          dstx, dsty, img_stream_len;
    u_char                      *img_stream, *p;
    ngx_int_t                    rc, code_size, img_margin, img_width;
    ngx_int_t                    fg_color, bg_color, x, y, posx, posy;
    ngx_str_t                    plain = ngx_null_string;
    ngx_buf_t                   *b;
    ngx_chain_t                  out;
    QRcode                      *code;
    gdImagePtr                   img, im;
    ngx_pool_cleanup_t          *cln;
    ngx_http_qrcode_options_t    opts;
    ngx_http_qrcode_loc_conf_t  *qlcf;

    rc = ngx_http_discard_request_body(r);
    if (rc != NGX_OK) {
        return rc;
    }

    qlcf = ngx_http_get_module_loc_conf(r, ngx_http_qrcode_module);

    if (ngx_http_qrcode_options(r, qlcf, &opts) != NGX_OK) {
        ngx_log_error(NGX_LOG_ERR, r->connection->log, 0,
                      "invalid qrcode parameters");
        return NGX_HTTP_INTERNAL_SERVER_ERROR;
    }

    if (opts.cp.len) {
        if (opts.cp.len > INT_MAX) {
            return NGX_HTTP_INTERNAL_SERVER_ERROR;
        }

        plain.data = ngx_pnalloc(r->pool,
                                 ngx_base64_decoded_length(opts.cp.len));
        if (plain.data == NULL) {
            return NGX_HTTP_INTERNAL_SERVER_ERROR;
        }

        if (ngx_decode_base64(&plain, &opts.cp) != NGX_OK) {
            ngx_log_error(NGX_LOG_ERR, r->connection->log, 0,
                          "qrcode base64 decode error");
            return NGX_HTTP_INTERNAL_SERVER_ERROR;
        }
    }

    code = QRcode_encodeString((char *) opts.txt.data, opts.version,
                               opts.level, opts.hint, opts.casesensitive);
    if (code == NULL) {
        ngx_log_error(NGX_LOG_ERR, r->connection->log, 0,
                      "failed to encode qrcode: %s", strerror(errno));
        return NGX_HTTP_INTERNAL_SERVER_ERROR;
    }

    code_size = opts.size / code->width;
    code_size = (code_size == 0) ? 1 : code_size;
    img_margin = opts.margin;
    if (img_margin > (INT_MAX - code->width * code_size) / 2) {
        QRcode_free(code);
        return NGX_HTTP_INTERNAL_SERVER_ERROR;
    }

    img_width = code->width * code_size + 2 * img_margin;

    if (opts.cp.len) {
        img = gdImageCreateTrueColor(img_width, img_width);

    } else {
        img = gdImageCreate(img_width, img_width);
    }

    if (img == NULL) {
        QRcode_free(code);
        return NGX_HTTP_INTERNAL_SERVER_ERROR;
    }

    fg_color = gdImageColorAllocate(img, opts.fg_color[0],
                                    opts.fg_color[1], opts.fg_color[2]);
    bg_color = gdImageColorAllocate(img, opts.bg_color[0],
                                    opts.bg_color[1], opts.bg_color[2]);

    gdImageFill(img, 0, 0, bg_color);

    p = code->data;

    for (y = 0; y < code->width; y++) {
        for (x = 0; x < code->width; x++) {
            if (*p & 1) {
                posx = x * code_size + img_margin;
                posy = y * code_size + img_margin;

                gdImageFilledRectangle(img, posx, posy,
                                       posx + code_size, posy + code_size,
                                       fg_color);
            }

            p++;
        }
    }

    QRcode_free(code);

    if (opts.cp.len) {
        im = gdImageCreateFromPngPtr(plain.len, plain.data);
        if (im == NULL) {
            gdImageDestroy(img);
            return NGX_HTTP_INTERNAL_SERVER_ERROR;
        }

        dstx = img_width / 2 - im->sx / 2;
        dsty = img_width / 2 - im->sy / 2;

        gdImageCopy(img, im, dstx, dsty, 0, 0, im->sx, im->sy);
        gdImageDestroy(im);
    }

    cln = ngx_pool_cleanup_add(r->pool, 0);
    if (cln == NULL) {
        gdImageDestroy(img);
        return NGX_HTTP_INTERNAL_SERVER_ERROR;
    }

    img_stream = gdImagePngPtr(img, &img_stream_len);
    gdImageDestroy(img);

    if (img_stream == NULL) {
        return NGX_HTTP_INTERNAL_SERVER_ERROR;
    }

    cln->handler = ngx_http_qrcode_cleanup;
    cln->data = img_stream;

    b = ngx_calloc_buf(r->pool);
    if (b == NULL) {
        return NGX_HTTP_INTERNAL_SERVER_ERROR;
    }

    r->headers_out.status = NGX_HTTP_OK;
    r->headers_out.content_length_n = img_stream_len;
    ngx_str_set(&r->headers_out.content_type, "image/png");

    rc = ngx_http_send_header(r);
    if (rc == NGX_ERROR || rc > NGX_OK || r->header_only) {
        return rc;
    }

    b->pos = img_stream;
    b->last = img_stream + img_stream_len;
    b->memory = 1;
    b->last_buf = (r == r->main);
    b->last_in_chain = 1;

    out.buf = b;
    out.next = NULL;

    return ngx_http_output_filter(r, &out);
}


static void
ngx_http_qrcode_cleanup(void *data)
{
    gdFree(data);
}
