#ifndef SRC_STATUS_H_
#define SRC_STATUS_H_
// Status for chip8_t results _maybe
typedef enum {
  STATUS_OK = 0,
  STATUS_ERR_NULL,
  STATUS_ERR_EMPTY,
  STATUS_ERR_ALLOC,
  STATUS_ERR_INVALID,
} status_t;

#endif // SRC_STATUS_H_
