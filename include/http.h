#ifndef HTTP_H
#define HTTP_H

#include <stddef.h>

#include "arena.h"
#include "constants.h"
#include "string_utils.h"

typedef struct S_http_field {
  fields_t type;
  string_t *data;
  struct S_http_field *next;
} http_header_field_t;

typedef struct {
  string_t *method;
  string_t *uri;
  string_t *version;
  http_header_field_t *fields;
} http_request_t;

http_request_t *http_handle_request(arena_t *memory, int sockfd);

#endif // !HTTP_H
