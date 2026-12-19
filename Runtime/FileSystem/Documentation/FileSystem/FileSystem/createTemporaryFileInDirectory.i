<section class="cxx entity method">

  <h1 id="Arcadia_FileSystem_createTemporaryFileInDirectory">Arcadia_FileSystem_createTemporaryFileInDirectory</h1>

  <my-signature><code>
  Arcadia_FilePath*<br>
  Arcadia_FileSystem_createTemporaryFileInDirectory<br>
  &nbsp;&nbsp;(<br>
  &nbsp;&nbsp;&nbsp;&nbsp;Arcadia_Thread* thread,<br>
  &nbsp;&nbsp;&nbsp;&nbsp;Arcadia_FileSystem* self,<br>
  &nbsp;&nbsp;&nbsp;&nbsp;Arcadia_FilePath* directory<br>
  &nbsp;&nbsp;)
  </code></my-signature>

  <my-summary>
  Exclusively create a uniquely named, empty regular file in the specified directory.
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
    <div>
      <div><code>Arcadia_FilePath* directory</code></div>
      <div>The path of the directory in which to create the file.</div>
    </div>
  </section>

  <section class="cxx return-value">
    <h1>Return value</h1>
    <p>A pointer to the <a href="#Arcadia_FilePath"><code>Arcadia_FilePath</code></a> of the created file. No native file handle is retained by this operation.</p>
  </section>

  <section class="cxx remarks">
    <h1>Remarks</h1>
    <p>This is a virtual operation. The directory must already exist and permit file creation. Relative directory paths are resolved by the native file system relative to the process working directory, subject to native path semantics. The operation does not create missing directories or fall back to the default temporary directory.</p>
    <p>The default Linux implementation uses <code>mkstemp</code>, which creates a file with owner read and write permissions (mode 0600, subject to the process file mode creation mask). The default Windows implementation uses <code>GetTempFileNameW</code> with a zero uniqueness argument, creating the file with the default security descriptor. Its directory path is limited to <code>MAX_PATH - 14</code> wide characters, excluding the terminating zero. Other native path restrictions also apply.</p>
    <p>The caller is responsible for deleting the created file, for example using  <a href="#Arcadia_FileSystem_deleteRegularFile"><code>Arcadia_FileSystem_deleteRegularFile</code></a>. The file persists until explicitly deleted. On failure after native creation, the default implementation attempts to remove the created file and preserves the primary error; cleanup cannot be guaranteed if the operating system refuses deletion.</p>
  </section>

  <section class="cxx errors">
    <h1>Errors</h1>
    <div>
      <div><code>Arcadia_Status_OperationFailed</code></div>
      <div>The directory is missing or inaccessible, native path conversion or creation failed, or a native resource could not be closed.</div>
    </div>
    <div>
      <div><code>Arcadia_Status_AllocationFailed</code></div>
      <div>Memory allocation failed.</div>
    </div>
    <p>Errors from path conversion and other runtime operations are propagated.</p>
  </section>

</section>
