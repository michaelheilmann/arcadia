<section class="cxx entity method">

  <h1 id="Arcadia_FileSystem_getTemporaryDirectory">Arcadia_FileSystem_getTemporaryDirectory</h1>

  <my-signature><code>
  Arcadia_FilePath*<br>
  Arcadia_FileSystem_getTemporaryDirectory<br>
  &nbsp;&nbsp;(<br>
  &nbsp;&nbsp;&nbsp;&nbsp;Arcadia_Thread* thread,<br>
  &nbsp;&nbsp;&nbsp;&nbsp;Arcadia_FileSystem* self<br>
  &nbsp;&nbsp;)
  </code></my-signature>

  <my-summary>
  Discover the default temporary directory without creating a file or directory.
  </my-summary>

  <section class="cxx parameters">
    <h1>Parameters</h1>
    <div>
      <div><code>Arcadia_Thread* thread</code></div>
      <div>The current thread.</div>
    </div>
    <div>
      <div><code>Arcadia_FileSystem* self</code></div>
      <div>The file-system instance.</div>
    </div>
  </section>

  <section class="cxx return-value">
    <h1>Return value</h1>
    <p>A pointer to the <a href="#Arcadia_FilePath"><code>Arcadia_FilePath</code></a> representing the selected directory.</p>
  </section>

  <section class="cxx remarks">
    <h1>Remarks</h1>
    <p>This is a virtual operation. The default Linux implementation selects the value of the <code>TMPDIR</code> environment variable if it is nonempty, and <code>/tmp</code> otherwise. The default Windows implementation obtains the path using <code>GetTempPathW</code>.</p>
    <p>The operation does not guarantee that the directory exists or is accessible for writing. The returned path may be relative. To create a temporary file in this directory, use <a href="#Arcadia_FileSystem_createTemporaryFileInDirectory"><code>Arcadia_FileSystem_createTemporaryFileInDirectory</code></a>, or use <a href="#Arcadia_FileSystem_createTemporaryFile"><code>Arcadia_FileSystem_createTemporaryFile</code></a> to perform both operations.</p>
  </section>

  <section class="cxx errors">
    <h1>Errors</h1>
    <div>
      <div><code>Arcadia_Status_OperationFailed</code></div>
      <div>Native discovery or conversion failed.</div>
    </div>
    <div>
      <div><code>Arcadia_Status_AllocationFailed</code></div>
      <div>Memory allocation failed.</div>
    </div>
    <p>Errors from path conversion and other runtime operations are propagated.</p>
  </section>

</section>
