/* http_client.c — HTTP/1.1 Client implementation
 *
 * Implement the functions below. Each function has a description in
 * the header file (include/http_client.h).
 *
 * Suggested implementation order:
 *   1. parse_url — URL decomposition
 *   2. build_request — serialize HTTP request
 *   3. parse_status_line — parse "HTTP/1.1 200 OK"
 *   4. parse_headers — parse header lines
 *   5. get_header — case-insensitive header lookup
 *   6. decode_chunked — chunked transfer decoding
 *   7. parse_response — full response parsing
 *   8. is_redirect — detect 3xx redirects
 *   9. tcp_connect — raw socket connection
 *  10. http_send — send request, receive response
 *  11. http_get / http_post — high-level API
 *
 * Key functions: socket(), connect(), send(), recv(), close(),
 *   getaddrinfo(), freeaddrinfo()
 */

#include "http_client.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

int parse_url(const char* url, ParsedUrl* parsed) {
    /* TODO: Parse URL into scheme, host, port, path */
    (void)url;
    (void)parsed;
    return -1;
}

int build_request(const HttpRequest* req, char* output, int output_size) {
    /* TODO: Build HTTP/1.1 request string */
    (void)req;
    (void)output;
    (void)output_size;
    return -1;
}

int parse_status_line(const char* raw, HttpResponse* response) {
    /* TODO: Parse "HTTP/1.1 200 OK\r\n" */
    (void)raw;
    (void)response;
    return -1;
}

int parse_headers(const char* raw, HttpResponse* response) {
    /* TODO: Parse header lines until \r\n\r\n */
    (void)raw;
    (void)response;
    return -1;
}

const char* get_header(const HttpResponse* response, const char* name) {
    /* TODO: Case-insensitive header lookup */
    (void)response;
    (void)name;
    return NULL;
}

int decode_chunked(const char* chunked, char* output, int output_size) {
    /* TODO: Decode chunked transfer encoding */
    (void)chunked;
    (void)output;
    (void)output_size;
    return -1;
}

int parse_response(const char* raw, int raw_len, HttpResponse* response) {
    /* TODO: Parse complete response (status + headers + body) */
    (void)raw;
    (void)raw_len;
    (void)response;
    return -1;
}

int is_redirect(const HttpResponse* response, char* location, int loc_size) {
    /* TODO: Check for 3xx status and extract Location header */
    (void)response;
    (void)location;
    (void)loc_size;
    return -1;
}

int tcp_connect(const char* host, int port) {
    /* TODO: Create TCP socket and connect to host:port */
    (void)host;
    (void)port;
    return -1;
}

int http_send(HttpRequest* req, HttpResponse* response) {
    /* TODO: Connect, send request, receive response */
    (void)req;
    (void)response;
    return -1;
}

int http_get(const char* url, HttpResponse* response) {
    /* TODO: GET request with redirect following */
    (void)url;
    (void)response;
    return -1;
}

int http_post(const char* url, const char* content_type,
              const char* body, int body_len, HttpResponse* response) {
    /* TODO: POST request */
    (void)url;
    (void)content_type;
    (void)body;
    (void)body_len;
    (void)response;
    return -1;
}
