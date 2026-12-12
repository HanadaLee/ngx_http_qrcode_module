# ngx_http_qrcode_module

The `ngx_http_qrcode_module` module generates QR codes and serves them as PNG images.

## Example Configuration

```nginx
http {
    server {
        listen 8080;

        location = /qr {
            qrcode_urlencode_txt $arg_text;
            qrcode_casesensitive 1;
            qrcode_size 240;
            qrcode_margin 40;
            qrcode_gen;
        }
    }
}
```

A request for `/qr?text=Hello%20World` returns a QR code containing `Hello World`.

## Installation

Install the development files for libqrencode and libgd. To build the module into nginx, add `--add-module=/path/to/ngx_http_qrcode_module` to the `./configure` command.

For conditional configuration, add `--add-module=/path/to/ngx_expr_module` before the QR code module.

## Conditional Configuration

With `ngx_expr_module`, each parameter can be selected independently in a `when` block. The first matching value in configuration order is used. Put an unconditional value after the conditional values or at an enclosing configuration level.

```nginx
http {
    expr large str_eq $arg_size large;

    qrcode_size 240;
    qrcode_margin 40;

    server {
        listen 8080;

        location = /qr {
            qrcode_urlencode_txt $arg_text;
            qrcode_casesensitive 1;

            when large {
                qrcode_size 480;
                qrcode_margin 88;
            }

            qrcode_gen;
        }
    }
}
```

A request for `/qr?text=Hello%20World&size=large` selects the larger size and margin. Without `size=large`, the location inherits both values from `http`.

## Directives

All directive parameters can contain variables. Values are evaluated when the request is processed. The `when` context requires `ngx_expr_module`.

### `qrcode_gen`

**Syntax:** `qrcode_gen;`

**Default:** —

**Context:** `location`

Enables QR code generation in the current location. The response has the `image/png` content type. A nonempty value from [`qrcode_txt`](#qrcode_txt) or [`qrcode_urlencode_txt`](#qrcode_urlencode_txt) is required.

### `qrcode_txt`

**Syntax:** `qrcode_txt text;`

**Default:** —

**Context:** `http`, `server`, `location`, `when`

Sets the text to encode without percent-decoding it. This directive and [`qrcode_urlencode_txt`](#qrcode_urlencode_txt) set the same parameter. If both are specified in the same context for the same condition, the last one takes effect.

### `qrcode_urlencode_txt`

**Syntax:** `qrcode_urlencode_txt text;`

**Default:** —

**Context:** `http`, `server`, `location`, `when`

Sets the text to encode after decoding `%XX` escapes. A `+` remains a literal plus sign. Use `%20` for a space.

### `qrcode_casesensitive`

**Syntax:** `qrcode_casesensitive 0 | 1;`

**Default:** `qrcode_casesensitive 0;`

**Context:** `http`, `server`, `location`, `when`

Controls whether the encoder preserves letter case. Set the value to `1` for case-sensitive data such as URL paths and tokens.

### `qrcode_size`

**Syntax:** `qrcode_size size;`

**Default:** `qrcode_size 4;`

**Context:** `http`, `server`, `location`, `when`

Sets the target width of the QR code in pixels, excluding the margin. Each square in the code occupies a whole number of pixels, with a minimum of one pixel per side. For example, a 21-square code with a target width of `240` is rendered at 231 pixels before margins are added.

### `qrcode_margin`

**Syntax:** `qrcode_margin size;`

**Default:** `qrcode_margin 4;`

**Context:** `http`, `server`, `location`, `when`

Sets the width of the blank border in pixels on each side of the QR code. A value of `0` removes the border.

### `qrcode_fg_color`

**Syntax:** `qrcode_fg_color color;`

**Default:** `qrcode_fg_color 000000;`

**Context:** `http`, `server`, `location`, `when`

Sets the foreground color as six hexadecimal RGB digits without a leading `#`, for example `002244`.

### `qrcode_bg_color`

**Syntax:** `qrcode_bg_color color;`

**Default:** `qrcode_bg_color FFFFFF;`

**Context:** `http`, `server`, `location`, `when`

Sets the background color as six hexadecimal RGB digits without a leading `#`. The margin uses the same color.

### `qrcode_level`

**Syntax:** `qrcode_level 0 | 1 | 2 | 3;`

**Default:** `qrcode_level 0;`

**Context:** `http`, `server`, `location`, `when`

Sets the error correction level. The values `0`, `1`, `2`, and `3` correspond to L, M, Q, and H, respectively. A higher level increases error correction and can require a larger symbol.

### `qrcode_version`

**Syntax:** `qrcode_version number;`

**Default:** `qrcode_version 1;`

**Context:** `http`, `server`, `location`, `when`

Sets the minimum QR code version from `1` to `10`. A value of `0` lets libqrencode select the smallest version that fits the input. The encoder can use a larger version if necessary.

### `qrcode_hint`

**Syntax:** `qrcode_hint 2 | 3;`

**Default:** `qrcode_hint 2;`

**Context:** `http`, `server`, `location`, `when`

Sets the encoding hint for libqrencode. Use `2` for byte data, including UTF-8 text, or `3` for Kanji encoded in Shift-JIS.

### `qrcode_cp`

**Syntax:** `qrcode_cp image;`

**Default:** —

**Context:** `http`, `server`, `location`, `when`

Places a Base64-encoded PNG image at the center of the QR code without resizing it. Supply only the Base64 data, without a data URI prefix. An empty value disables the overlay.

## Authors

- dcshi (施俊伟) <dcshi@qq.com>
- detailyang <detailyang@gmail.com>

## Copyright and License

This module is licensed under the BSD license.

- Copyright (C) 2013, by dcshi(施俊伟). <dcshi@qq.com>
- Copyright (C) 2016, by detailyang. <detailyang@gmail.com>
- Copyright (C) Hanada

All rights reserved.

Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met:

- Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.

- Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
