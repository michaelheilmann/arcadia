<section class="cxx entity method">
  <h1 id="Arcadia_FileSystem_replaceRegularFile">Arcadia_FileSystem_replaceRegularFile</h1>
  <my-signature><code>
  void<br>
  Arcadia_FileSystem_replaceRegularFile<br>
  &nbsp;&nbsp;(<br>
  &nbsp;&nbsp;&nbsp;&nbsp;Arcadia_Thread* thread,<br>
  &nbsp;&nbsp;&nbsp;&nbsp;Arcadia_FileSystem* self,<br>
  &nbsp;&nbsp;&nbsp;&nbsp;Arcadia_FilePath* source,<br>
  &nbsp;&nbsp;&nbsp;&nbsp;Arcadia_FilePath* destination<br>
  &nbsp;&nbsp;)
  </code></my-signature>
  <my-summary>Atomically publish a prepared regular file at a different path.</my-summary>
  <section class="cxx parameters">
    <h1>Parameters</h1>
    <div><div><code>Arcadia_Thread* thread</code></div><div>The current thread.</div></div>
    <div><div><code>Arcadia_FileSystem* self</code></div><div>The file-system instance.</div></div>
    <div><div><code>Arcadia_FilePath* source</code></div><div>The prepared regular file.</div></div>
    <div><div><code>Arcadia_FilePath* destination</code></div><div>The publication path.</div></div>
  </section>
  <section class="cxx remarks">
    <h1>Remarks</h1>
    <p>This virtual operation moves the source directory entry to the destination, replacing an existing regular file or creating the destination entry if absent. The source and destination must be distinct files, not aliases or hard links to the same file. On success the source name is consumed. Other hard links to either file are unaffected. The source file must be fully prepared and closed by the caller before publication.</p>
    <p>The default implementation uses POSIX <code>rename</code> or Windows <code>MoveFileExA</code> with <code>MOVEFILE_REPLACE_EXISTING</code>. No copy or delete-first fallback is used. Cross-filesystem moves are not supported. Atomic visibility is subject to native filesystem support; network filesystems and exceptional I/O failures may have weaker failure guarantees. Windows sharing restrictions can prevent replacement. Windows device namespace, UNC and alternate data stream paths are not supported by this implementation.</p>
    <p>The final source and destination components must not be symbolic links, reparse points, directories or special files. These checks are not race-free: callers must control the paths and parent directories, keep the process working directory stable for relative paths, and prevent conflicting namespace changes during the call. Concurrent readers may retain old open handles where supported; no writer serialization is provided.</p>
    <p>On ordinary failure neither entry is removed; the caller retains responsibility for the source, including temporary-file cleanup. This operation does not write or synchronize data, preserve the replaced file's metadata, or guarantee persistence after power loss.</p>
  </section>
  <section class="cxx errors">
    <h1>Errors</h1>
    <div><div><code>Arcadia_Status_OperationFailed</code></div><div>Invalid path or file type, alias, unsupported movement, native error or native path conversion failure.</div></div>
    <div><div><code>Arcadia_Status_AllocationFailed</code></div><div>Allocation of a native path copy failed.</div></div>
    <p>Other errors from runtime path conversion propagate.</p>
  </section>
</section>
