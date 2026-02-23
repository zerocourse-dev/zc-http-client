# HTTP Client from Scratch

A ZeroCourse project for Course 7.1: Network Fundamentals and Application Layer.

## What You'll Build

An HTTP/1.1 client using raw TCP sockets in C. No `libcurl` — you'll implement URL parsing, request building, response parsing (including chunked transfer encoding), redirect following, and socket I/O from scratch.

### Functions

| Function | Description |
|----------|-------------|
| `parse_url(url, parsed)` | Decompose URL into scheme, host, port, path |
| `build_request(req, output, size)` | Serialize an HttpRequest into a raw HTTP string |
| `parse_status_line(raw, response)` | Parse "HTTP/1.1 200 OK\r\n" |
| `parse_headers(raw, response)` | Parse header lines until \r\n\r\n |
| `get_header(response, name)` | Case-insensitive header lookup |
| `decode_chunked(chunked, output, size)` | Decode chunked transfer encoding |
| `parse_response(raw, len, response)` | Parse complete response (status + headers + body) |
| `is_redirect(response, location, size)` | Check for 3xx redirect, extract Location |
| `tcp_connect(host, port)` | Open a TCP socket to host:port |
| `http_send(req, response)` | Send request, receive and parse response |
| `http_get(url, response)` | GET with redirect following |
| `http_post(url, type, body, len, response)` | POST with body |

## Getting Started

1. Build and run the tests (they will all fail initially):
   ```bash
   make test
   ```

2. Open `src/http_client.c` and implement each function.

3. Run the tests again to check your progress.

## Tips

- Start with `parse_url` — everything else needs it. Use `strstr` to find `://`, then parse host, port, and path.
- `build_request` uses `snprintf` to format the request. Don't forget `\r\n` line endings and the blank line after headers.
- `parse_status_line`: use `sscanf` to extract version, code, and text from "HTTP/1.1 200 OK".
- `parse_headers`: scan line by line until you hit `\r\n\r\n`. Split each line at the first `:`.
- `get_header`: use `strcasecmp` for case-insensitive comparison.
- `decode_chunked`: each chunk is `<hex size>\r\n<data>\r\n`. Parse the hex size with `strtol(..., NULL, 16)`, read that many bytes, repeat until size is 0.
- `tcp_connect`: use `getaddrinfo` + `socket` + `connect`. Don't forget `freeaddrinfo`.

### HTTP/1.1 Request Format

```
GET /path HTTP/1.1\r\n
Host: example.com\r\n
\r\n
```

### HTTP/1.1 Response Format

```
HTTP/1.1 200 OK\r\n
Content-Type: text/html\r\n
Content-Length: 13\r\n
\r\n
Hello, World!
```

## Running Tests

```bash
make test    # Build and run all tests
make clean   # Remove build artifacts
```
