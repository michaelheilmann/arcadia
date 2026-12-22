<section id="ConceptsAndTerms">
  <h2>Concepts and Terms</h2>
  <dl class="definition-list">
    <dt>Template</dt>
    <dd>A UTF-8 text file containing ordinary text and computational regions.
    Ordinary text is copied to the output in order.</dd>
    <dt>Computational region</dt>
    <dd>A region delimited by <code>&lt;@</code> and <code>@&gt;</code>, containing invocation statements terminated by semicolons. Use <code>&lt;@ emit(name); @&gt;</code> to output a named value.</dd>
    <dt>Environment</dt>
    <dd>A collection of named values. Zero or more DDL map files supply
    string-valued variables; built-in procedures come from the default
    environment. Later files shadow earlier files; user-defined names can shadow built-in names.</dd>
    <dt>Include</dt>
    <dd>An invocation that inserts the evaluated content of another template.
    Paths are interpreted relative to the Template Engine process working
    directory, not relative to the including template.</dd>
    <dt>Target</dt>
    <dd>The text file receiving the rendered output of an invocation.</dd>
    <dt>Dependency file</dt>
    <dd>The build dependency description identifying the target and all
    directly and transitively read template files and supplied environment files. It enables incremental
    rebuilds and must not be confused with rendered output.</dd>
  </dl>
  <p>The CLI processes one top-level source template per invocation. Included
  templates share the invocation's environment and contribute to the same
  output file. See <a href="#TemplateLanguage">Template Language</a> for
  the supported constructs and <a href="#ModuleInterface">Module Interface</a>
  for the command-line and build integration.</p>
</section>
