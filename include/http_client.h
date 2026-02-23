/* http_client.h — HTTP/1.1 Client from Scratch
 *
 * A minimal HTTP client using raw TCP sockets. Supports GET and POST,
 * response header parsing, chunked transfer encoding, and redirects.
 *
 * The client is decomposed into testable functions: URL parsing,
 * request building, response parsing, and socket I/O.
 */

#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H

#include <stdbool.h>

/* ── Constants ── */
#define HTTP_MAX_HEADERS    32
#define HTTP_MAX_HEADER_LEN 1024
#define HTTP_MAX_URL_LEN    2048
#define HTTP_MAX_BODY_LEN   65536
#define HTTP_MAX_REDIRECTS  5

/* ── URL components ── */
typedef struct {
    char scheme[16];                     /* "http" or "https" */
    char host[256];                      /* Hostname */
    int  port;                           /* Port (default 80) */
    char path[HTTP_MAX_URL_LEN];         /* Path including query string */
} ParsedUrl;

/* ── A single HTTP header ── */
typedef struct {
    char name[HTTP_MAX_HEADER_LEN];
    char value[HTTP_MAX_HEADER_LEN];
} HttpHeader;

/* ── HTTP response ── */
typedef struct {
    int        status_code;              /* e.g. 200, 301, 404 */
    char       status_text[64];          /* e.g. "OK", "Not Found" */
    HttpHeader headers[HTTP_MAX_HEADERS];
    int        header_count;
    char       body[HTTP_MAX_BODY_LEN];
    int        body_len;
} HttpResponse;

/* ── HTTP request ── */
typedef struct {
    char method[16];                     /* GET, POST, etc. */
    ParsedUrl url;
    HttpHeader headers[HTTP_MAX_HEADERS];
    int        header_count;
    char       body[HTTP_MAX_BODY_LEN];  /* Request body (for POST) */
    int        body_len;
} HttpRequest;

/* ── URL Parsing ── */

/* Parse a URL string into components.
 * Handles "http://host:port/path" and "http://host/path".
 * Defaults: scheme="http", port=80, path="/".
 *
 * @return 0 on success, -1 on error
 */
int parse_url(const char* url, ParsedUrl* parsed);

/* ── Request Building ── */

/* Build an HTTP/1.1 request string from an HttpRequest struct.
 * Writes to output buffer. Includes Host header automatically.
 *
 * @param req       [HttpRequest*] the request to serialize
 * @param output    [char*] buffer for the raw request string
 * @param output_size [int] size of output buffer
 * @return number of bytes written, or -1 on error
 */
int build_request(const HttpRequest* req, char* output, int output_size);

/* ── Response Parsing ── */

/* Parse the status line from an HTTP response.
 * Input: "HTTP/1.1 200 OK\r\n..."
 *
 * @param raw       [const char*] raw response data
 * @param response  [HttpResponse*] output (status_code and status_text set)
 * @return number of bytes consumed, or -1 on error
 */
int parse_status_line(const char* raw, HttpResponse* response);

/* Parse headers from raw response data (after status line).
 * Headers end at "\r\n\r\n".
 *
 * @param raw       [const char*] raw data starting at first header
 * @param response  [HttpResponse*] output (headers array populated)
 * @return number of bytes consumed (including final \r\n\r\n), or -1 on error
 */
int parse_headers(const char* raw, HttpResponse* response);

/* Get a header value by name (case-insensitive).
 *
 * @return header value string, or NULL if not found
 */
const char* get_header(const HttpResponse* response, const char* name);

/* Decode a chunked transfer-encoded body.
 * Input: "5\r\nHello\r\n6\r\n World\r\n0\r\n\r\n"
 * Output: "Hello World"
 *
 * @param chunked     [const char*] raw chunked data
 * @param output      [char*] decoded output buffer
 * @param output_size [int] size of output buffer
 * @return decoded length, or -1 on error
 */
int decode_chunked(const char* chunked, char* output, int output_size);

/* Parse a complete HTTP response (status + headers + body).
 * Handles both Content-Length and chunked transfer encoding.
 *
 * @param raw       [const char*] complete raw response
 * @param raw_len   [int] length of raw data
 * @param response  [HttpResponse*] output
 * @return 0 on success, -1 on error
 */
int parse_response(const char* raw, int raw_len, HttpResponse* response);

/* Check if the response is a redirect (3xx status).
 * If so, extract the Location header value.
 *
 * @param response  [const HttpResponse*] parsed response
 * @param location  [char*] output buffer for redirect URL
 * @param loc_size  [int] size of location buffer
 * @return 1 if redirect, 0 if not, -1 on error
 */
int is_redirect(const HttpResponse* response, char* location, int loc_size);

/* ── Socket I/O ── */

/* Connect to a host:port via TCP and return the socket fd.
 * @return socket fd on success, -1 on error
 */
int tcp_connect(const char* host, int port);

/* Send a full HTTP request and receive the response.
 * Handles connection, send, receive, and close.
 *
 * @param req       [HttpRequest*] the request
 * @param response  [HttpResponse*] output
 * @return 0 on success, -1 on error
 */
int http_send(HttpRequest* req, HttpResponse* response);

/* Perform a GET request to the given URL.
 * Follows redirects up to HTTP_MAX_REDIRECTS times.
 *
 * @param url       [const char*] URL to fetch
 * @param response  [HttpResponse*] output
 * @return 0 on success, -1 on error
 */
int http_get(const char* url, HttpResponse* response);

/* Perform a POST request to the given URL with a body.
 *
 * @param url          [const char*] URL to post to
 * @param content_type [const char*] Content-Type header value
 * @param body         [const char*] request body
 * @param body_len     [int] length of body
 * @param response     [HttpResponse*] output
 * @return 0 on success, -1 on error
 */
int http_post(const char* url, const char* content_type,
              const char* body, int body_len, HttpResponse* response);

#endif /* HTTP_CLIENT_H */
