<section id="Specification">
  <h2>Specification</h2>
  <p>This section describes the behavior implemented by the current scanner,
  parser, evaluator, and CLI. Constructs identified as future work are not
  part of the current language.</p>

  <h3 id="TemplateLanguage">Template Language</h3>
  <p>A template consists of ordinary UTF-8 text and computational regions.
  Ordinary text is copied unchanged, including at signs. A region begins with
  <code>&lt;@</code> and ends with <code>@&gt;</code>. Invocations used as statements
  end with a semicolon.</p>
  <table>
    <thead><tr><th>Source spelling</th><th>Effect</th></tr></thead>
    <tbody>
      <tr><td><code>&lt;@ emit(name); @&gt;</code></td><td>Emit a named environment value.</td></tr>
      <tr><td><code>&lt;@ emit("text"); @&gt;</code></td><td>Emit a string literal.</td></tr>
      <tr><td><code>&lt;@ emit(year()); @&gt;</code></td><td>Emit the result of a value-producing invocation.</td></tr>
      <tr><td><code>&lt;@ include("path"); @&gt;</code></td><td>Evaluate and insert another template.</td></tr>
    </tbody>
  </table>
  <p>Invocation arguments may be names, string literals or nested value-producing
  invocations, separated by commas. Output is explicit: <code>emit</code> writes
  a value and <code>include</code> inserts a template. Delimiters inside quoted
  strings are not region boundaries. To output a literal opener, use
  <code>&lt;@ emit("&lt;@"); @&gt;</code>.</p>
  <p>An undefined variable, an attempt to invoke a non-procedure, a syntax
  error, or an invalid procedure argument causes evaluation to fail. Template
  content is evaluated from left to right; a failure prevents successful
  completion of the invocation.</p>

  <h3>Environment and name resolution</h3>
  <p>Each supplied environment file is parsed as an
  <a href="<@ emit(siteAddress); @>/specifications/data-definition-language">Arcadia DDL</a>
  value of type <em>Map</em>. Every entry value must be a DDL string.
  An absent environment file yields no user variables; built-in procedures
  remain available. Files are loaded in command-line order; names in later
  files shadow names in earlier files, which in turn shadow the default
  environment, including built-in procedures. Every supplied file must be valid.</p>
  <pre><code>{
  title : "Arcadia",
  description : "Template example",
}</code></pre>
  <p>Use <code>&lt;@ emit(title); @&gt;</code> to insert the value of <code>title</code>.
  Invoking that string as <code>&lt;@ emit(title()); @&gt;</code> is an error.</p>

  <h3>Built-in procedures</h3>
  <p>All date/time procedures below take no arguments and use <strong>UTC</strong>.
  Values are evaluated when the procedure runs, not frozen when processing
  starts.</p>
  <table class="invocation-directives">
    <thead><tr><th>Procedure</th><th>Result</th></tr></thead>
    <tbody>
      <tr><td><code>include("path")</code></td><td>Evaluate and insert a file; one string argument, resolved relative to the process working directory.</td></tr>
      <tr><td><code>dayOfWeek()</code></td><td>Weekday number, Monday = 1 through Sunday = 7 (UTC).</td></tr>
      <tr><td><code>dayOfWeekName()</code></td><td>English weekday name (UTC).</td></tr>
      <tr><td><code>dayOfMonth()</code></td><td>Day number, 1 through 31 (UTC).</td></tr>
      <tr><td><code>month()</code></td><td>Month number, 1 through 12 (UTC).</td></tr>
      <tr><td><code>monthName()</code></td><td>English month name (UTC).</td></tr>
      <tr><td><code>year()</code></td><td>Four-digit year in the current Gregorian calendar (UTC).</td></tr>
    </tbody>
  </table>
  <p><code>emit</code> and <code>include</code> are handled by the evaluator rather than registered as
  ordinary environment procedures. Recursive includes, including indirect
  cycles, fail rather than producing infinite output. Example:</p>
  <pre><code>&lt;main&gt;
  &lt;@ include("section.i"); @&gt;
&lt;/main&gt;</code></pre>

  <h3>Output, dependencies, and failure behavior</h3>
  <p>The required dependency file describes the generated target as dependent
  on the source file, every supplied environment file, and every transitively included file. It is designed for
  CMake dependency tracking (including Ninja depfiles); included templates
  are inputs, not additional generated targets. A change to a nested include
  therefore requires regeneration of the final output.</p>
  <p>On a successful invocation the CLI writes the rendered target file and
  the dependency file. The target is overwritten if it already exists as a
  regular file. The CLI requires parent directories to exist and does not
  guarantee atomic replacement of the output. Read, parse, evaluate, and
  write failures cause an unsuccessful invocation; no rollback of output
  files is promised.</p>
  <p>The CLI returns <code>EXIT_SUCCESS</code> on success and
  <code>EXIT_FAILURE</code> on failure. No stable numeric exit-code taxonomy
  or machine-readable diagnostics format is currently exposed. The present
  <code>--help</code> implementation prints usage but also returns failure.
  Do not interpret a nonzero status from <code>--help</code> as a render error.</p>

  <h3>Not currently supported</h3>
  <p>Loop directives, user-defined statements, general expressions, and
  user-defined procedures are possible future language extensions, not
  available features of this implementation.</p>
</section>
