#include <linux/stat.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "arena.h"
#include "constants.h"
#include "http.h"
#include "log.h"
#include "string_utils.h"

bool check_method(string_t *data) {
  if (data->length == 3) {
    return memcmp("GET", data->data, 3) == 0;
  }

  return false;
}

bool check_version(string_t *data) {
  if (data->length == 8) {
    return memcmp("HTTP/", data->data, 5) == 0;
  }
  return false;
}

bool check_field(string_t *field) {
  (void)field;
  return true;
}

string_t *http_get_request(arena_t *memory, int sockfd) {
  string_t *buffer =
      string_create_from_len(memory, nullptr, (size_t)MAX_REQUEST_SIZE);
  if (buffer == nullptr) {
    return nullptr;
  }

  ssize_t bytes_read = read(sockfd, buffer->data, MAX_REQUEST_SIZE - 1);
  if (bytes_read <= 0) {
    return nullptr;
  }
  buffer->data[bytes_read] = '\0';

  return buffer;
}

http_request_t *parse_header(arena_t *memory, string_t *buffer) {
  if (buffer == nullptr || buffer->data == nullptr || buffer->length == 0) {
    return nullptr;
  }

  http_request_t *request =
      (http_request_t *)arena_alloc(memory, sizeof(http_request_t));
  request->method = nullptr;
  request->uri = nullptr;
  request->version = nullptr;
  request->fields = nullptr;
  if (request == nullptr) {
    return nullptr;
  }

  char *current = buffer->data;
  char *current_token_start = buffer->data;
  http_tokens_t current_token = TOKEN_METHOD;

  for (; *current != '\0' || *current != '\n'; current++) {
    switch (*current) {
    case '\r':
      if (*(current + 1) == '\n' || current_token == TOKEN_VERSION) {
        request->version =
            string_create_from_len(memory, current_token_start,
                                   (size_t)(current - current_token_start));
        if (!check_version(request->version)) {
          return nullptr;
        }
        buffer->data = current + 2;
        return request;
      }
      return nullptr;
    case ' ':
      switch (current_token) {
      case TOKEN_METHOD:
        request->method =
            string_create_from_len(memory, current_token_start,
                                   (size_t)(current - current_token_start));
        if (!check_method(request->method)) {
          return nullptr;
        }
        current_token = TOKEN_URI;
        current_token_start = current + 1;
        break;
      case TOKEN_URI:
        request->uri =
            string_create_from_len(memory, current_token_start,
                                   (size_t)(current - current_token_start));
        current_token = TOKEN_VERSION;
        current_token_start = current + 1;
        break;
      case TOKEN_VERSION:
        return nullptr;
      default:
        break;
      }
    default:
      break;
    }
  }
  return nullptr;
}

// http_request_t *parse_fields(arena_t *memory, string_t *buffer,
//                              http_request_t *request) {
//   if (buffer == nullptr || request == nullptr) {
//     return nullptr;
//   }
//
//   return request;
// }

http_request_t *http_handle_request(arena_t *memory, int sockfd) {
  if (sockfd < 0) {
    return nullptr;
  }

  string_t *buffer = http_get_request(memory, sockfd);
  if (buffer == nullptr) {
    return nullptr;
  }

  http_request_t *request = parse_header(memory, buffer);
  if (request == nullptr) {
    return nullptr;
  }

  log_trace("method: \"%s\", uri: \"%s\", version: \"%s\"",
            request->method->data, request->uri->data, request->version->data);

  return request;
}
