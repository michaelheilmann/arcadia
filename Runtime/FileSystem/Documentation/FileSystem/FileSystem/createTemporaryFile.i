<section class="cxx entity method">

  <h1 id="Arcadia_FileSystem_createTemporaryFile">Arcadia_FileSystem_createTemporaryFile</h1>

  <my-signature><code>
  Arcadia_FilePath*<br>
  Arcadia_FileSystem_createTemporaryFile<br>
  &nbsp;&nbsp;(<br>
  &nbsp;&nbsp;&nbsp;&nbsp;Arcadia_Thread* thread,<br>
  &nbsp;&nbsp;&nbsp;&nbsp;Arcadia_FileSystem* self<br>
  &nbsp;&nbsp;)
  </code></my-signature>

  <my-summary>
  Create a uniquely named, empty regular file in the default temporary directory.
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
    <p>A pointer to the <a href="#Arcadia_FilePath"><code>Arcadia_FilePath</code></a> of the created file.</p>
  </section>

  <section class="cxx remarks">
    <h1>Remarks</h1>
    <p>This nonvirtual convenience operation calls <a href="#Arcadia_FileSystem_getTemporaryDirectory"><code>Arcadia_FileSystem_getTemporaryDirectory</code></a> and then <a href="#Arcadia_FileSystem_createTemporaryFileInDirectory"><code>Arcadia_FileSystem_createTemporaryFileInDirectory</code></a> with the discovered path. The file ownership, permissions, native path restrictions, and cleanup semantics are those of the latter operation. The caller must delete the file when it is no longer needed.</p>
  </section>

  <section class="cxx errors">
    <h1>Errors</h1>
    <p>Errors from <a href="#Arcadia_FileSystem_getTemporaryDirectory"><code>Arcadia_FileSystem_getTemporaryDirectory</code></a> and <a href="#Arcadia_FileSystem_createTemporaryFileInDirectory"><code>Arcadia_FileSystem_createTemporaryFileInDirectory</code></a> are propagated.</p>
  </section>

</section>
