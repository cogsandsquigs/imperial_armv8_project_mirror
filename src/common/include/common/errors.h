#ifndef ERRORS_H
#define ERRORS_H

/// TRY macro that takes a function call that returns `int` and has a *last
/// parameter* `some_t* error`. It expects that the function calling it also
/// returns `int` and has a *last parameter* `some_t* error`.
///
/// If the `int` is 0, nothing happens. Otherwise, it will return the same int,
/// and populate the callee's `error` parameter with the error from the called
/// function.
///
/// NOTE: The format of the macro call, assuming the function call has a format
/// ```
/// int result = foo(arg1, arg2, ..., argn, &error);
/// ```
/// is
/// ```
/// TRY(foo, arg1, arg2, ..., argn);
/// ```
///
/// NOTE: The `error` parameter is passed automatically, no need to populate it.
#define TRY(func, ...)                                                         \
    void* __try_error_ptr = nullptr;                                           \
    if (func(__VA_ARGS__, __try_error_ptr) != 0) {                             \
        error = __try_error_ptr;                                               \
        return -1;                                                             \
    }                                                                          \
    error = nullptr

/// Like `TRY`, but for functions that do not return an error pointer. Takes in
/// a call to a function that returns `int` and has no error pointer.
#define TRY_NOPTR(call)                                                        \
    if ((call) != 0) {                                                         \
        return -1;                                                             \
    }

/// Creates an error with your custom structure. If it's a nullptr, then it
/// allocates new memory for it, otherwise it uses the pointer you passed.
///
/// NOTE:  It expects that the function calling it also returns `int` and has a
/// *last parameter* `some_t* error`.
#define CREATE_ERROR(value)                                                    \
    if (error != nullptr) {                                                    \
        free(error);                                                           \
    }                                                                          \
    error = malloc(sizeof(*error));                                            \
    if (error == nullptr) {                                                    \
        fprintf(stderr, "Error: Out of memory!\n");                            \
        return -1;                                                             \
    }                                                                          \
    *error = value;                                                            \
    return -1

#define PANIC(msg) panic(__FILE__, __LINE__, msg)

[[noreturn]]
void panic(const char* file, int line, const char* message);

#endif // !ERRORS_H
