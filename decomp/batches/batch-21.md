| Address | Guessed Name | Category | Purpose | Key Strings/Calls |
|---|---|---|---|---|
| 0x0043a411 | stream_putc_flush | CRT | Write one byte to a buffered stream, flushing/refilling buffer when needed | FUN_00439bb8 |
| 0x0043a446 | stream_putc_repeat | CRT | Write the same byte N times to a stream | FUN_0043a411 |
| 0x0043a477 | stream_write_chars | CRT | Write N bytes from a char buffer to a stream | FUN_0043a411 |
| 0x0043a4af | varargs_read_i32 | CRT | Fetch and advance a 32-bit vararg | pointer arithmetic |
| 0x0043a4bc | varargs_read_i64 | CRT | Fetch and advance a 64-bit vararg | pointer arithmetic |
| 0x0043a4cc | varargs_read_i16 | CRT | Fetch and advance a 16-bit vararg | pointer arithmetic |
| 0x0043a4da | cxx_frame_handler | CRT | MSVC C++ exception frame handler dispatch | magic 0x19930520, FUN_0043a575 |
| 0x0043a575 | cxx_catch_dispatch | CRT | Match thrown type to catch handlers and unwind | FUN_0043a7d2, FUN_0043a8e3 |
| 0x0043a728 | cxx_unwind_default | CRT | Default unwind path when no catch matches | FUN_00438377, FUN_0043a8e3 |
| 0x0043a7d2 | cxx_type_match | CRT | Compare exception type info and flags | _strcmp |
| 0x0043a82f | cxx_call_dtors | CRT | Invoke destructor frames during stack unwind | __CallSettingFrame_12 |
| 0x0043a8e3 | cxx_catch_setup | CRT | Prepare catch block and transfer control | FUN_0043a82f, FUN_0043a95e |
| 0x0043a95e | cxx_try_block | CRT | Set exception globals and enter try block | FUN_004382fe |
| 0x0043aa2b | cxx_abnormal_term | CRT | Cleanup on abnormal termination | __abnormal_termination |
| 0x0043aaa3 | cxx_typeid_match | CRT | Type-info/RTTI matching helper | FUN_0043dea5, FUN_0043dec1 |
| 0x0043ac67 | cxx_invoke_dtor | CRT | Invoke one destructor from exception record | FUN_0043826b |
| 0x0043acce | cxx_base_offset | CRT | Compute base-class pointer adjustment | pointer arithmetic |
| 0x0043ad00 | call_setting_frame | CRT | NLG helper to call a function with frame | __NLG_Notify1 |
| 0x0043ad4c | cxx_terminate | CRT | Call terminate handler then cleanup | FUN_0043df64 |
| 0x0043adad | cxx_invalid_param | CRT | Report invalid parameter and terminate | PTR_FUN_00447490, FUN_0043ad4c |
| 0x0043aebf | stdio_lock_stream | CRT | Lock a stream or static lock by address | EnterCriticalSection |
| 0x0043aeee | stdio_lock_index | CRT | Lock by small index or stream pointer | FUN_0043c647, EnterCriticalSection |
| 0x0043af11 | stdio_unlock_stream | CRT | Unlock a stream or static lock by address | LeaveCriticalSection |
| 0x0043af40 | stdio_unlock_index | CRT | Unlock by small index or stream pointer | FUN_0043c6a8, LeaveCriticalSection |
| 0x0043af63 | stdio_init_locks | CRT | Initialize CRT critical sections/locks | (lock init) |
| 0x0043b11f | file_seek | CRT | Seek in a CRT FILE using SetFilePointer | SetFilePointer |
| 0x0043b184 | file_ungetc | CRT | Push a character back into stream buffer | FUN_0043b11f |
| 0x0043b1f7 | lowio_read | CRT | Low-level read from file descriptor | ReadFile |
| 0x0043b2d3 | lowio_write | CRT | Low-level write to file descriptor | WriteFile |
| 0x0043b338 | stream_read_text | CRT | Buffered/text-mode fread/read translation | ReadFile, FUN_0043b184 |