<div class="news-item">

  <div class="news-item-header">

    <h2>2026-12-11</h2>

  </div>

  <div class="news-item-body">
    <h3>Layered environments for the Arcadia Template Engine</h3>
    <p>The <a href="<@ emit(siteAddress); @>/Arcadia/TemplateEngine/index.html">Arcadia Template Engine</a> gains support for multiple environment files in a single rendering invocation. Shared project settings, reusable documentation variables, and page-specific settings can now be maintained independently instead of duplicating a complete environment for each page.</p>
    <p>Repeat the <code>--environment</code> option to supply files in order. Later files shadow earlier definitions while retaining unrelated variables and the default environment. The CMake <code>OnTemplateEngine</code> interface supports the same ordering, and every supplied file is tracked as a build dependency for incremental regeneration.</p>
    <p>Existing single-file invocations remain supported. See <a href="https://github.com/michaelheilmann/arcadia-alm/issues/264">ALM issue 264</a> for implementation and verification status.</p>
  </div>

</div>
