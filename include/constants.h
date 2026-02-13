#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <stddef.h>
constexpr size_t ONE_KB = 1024ULL;
constexpr size_t ONE_MB = 1024ULL * 1024ULL;
constexpr size_t ONE_GB = 1024ULL * 1024ULL * 1024ULL;

#define KB(n) ((size_t)(n) * ONE_KB)
#define MB(n) ((size_t)(n) * ONE_MB)
#define GB(n) ((size_t)(n) * ONE_GB)

enum {
  BACKLOG = 1,
};

typedef enum {
  MAX_METHOD = 7,
  MAX_URI = KB(2),
  MAX_REQUEST_SIZE = KB(8),
} http_limits_enum;

typedef enum {
  /* general */
  FIELD_Cache_Control,
  FIELD_Connection,
  FIELD_Date,
  FIELD_Pragma,
  FIELD_Trailer,
  FIELD_Transfer_Encoding,
  FIELD_Upgrade,
  FIELD_Via,
  FIELD_Warning,

  /* request */
  FIELD_Accept,
  FIELD_Accept_Charset,
  FIELD_Accept_Encoding,
  FIELD_Accept_Language,
  FIELD_Authorization,
  FIELD_Expect,
  FIELD_From,
  FIELD_Host,
  FIELD_If_Match,
  FIELD_If_Modified_Since,
  FIELD_If_None_Match,
  FIELD_If_Range,
  FIELD_If_Unmodified_Since,
  FIELD_Max_Forwards,
  FIELD_Proxy_Authorization,
  FIELD_Range,
  FIELD_Referer,
  FIELD_TE,
  FIELD_User_Agent,

  /* entity */
  FIELD_Allow,
  FIELD_Content_Encoding,
  FIELD_Content_Language,
  FIELD_Content_Length,
  FIELD_Content_Location,
  FIELD_Content_MD5,
  FIELD_Content_Range,
  FIELD_Content_Type,
  FIELD_Expires,
  FIELD_Last_Modified,
} fields_t;

typedef enum {
  TOKEN_NULL,
  TOKEN_METHOD,
  TOKEN_URI,
  TOKEN_VERSION,
  TOKEN_FIELD,
  TOKEN_FIELD_DATA,
} http_tokens_t;

#endif // !CONSTANTS_H
