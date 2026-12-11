# Documentation Guidelines

## Module Documentation Structure

- Organize module documentation into the following four document types. Include only the document types that are useful for the module.
- Provide an introduction when readers need a quick start. Make it tutorial-oriented and example-driven. Show how to use the module before explaining every detail.
- Provide concepts and terms when readers need background knowledge to use, maintain, or extend the module effectively. Define the module's vocabulary and explain the underlying model. For example, a mathematics module may need the relevant mathematical background.
- Provide a specification when the module defines a formal system, language, data format, protocol, or behavior that must be described normatively. For example, a programming language module may need a language specification.
- Provide a module interface document for the public surface of the module. Document public types, functions, constants, declarations, events, configuration points, and externally visible behavior.

## Naming

- Prefer `Introduction`, `Concepts and Terms`, `Specification`, and `Module Interface` as document titles unless local documentation already uses clearer established names.
- Avoid the term `API documentation` when a more precise term such as `Module Interface` or `Module Reference` fits.

## Authoring Rules

- Keep these document types distinct. Do not bury normative specification text inside tutorial prose, and do not turn the module interface into a quick-start guide.
- Treat introductions, concepts and terms, and specifications as optional. Treat the module interface as required when the module has a public interface.
- Keep documentation near the module it describes unless the repository already provides a shared documentation location for that document type.
- Put implementation-independent, book-like mathematical material in `Documentation/Specifications/MDNP`. This includes mathematical definitions, notation, concepts, lemmas, theorems, proofs, and derivations.
- Module documentation should reference the corresponding MDNP sections instead of duplicating mathematical foundations. Keep module-specific conventions, public interface contracts, implementation details, and implementation-specific numerical behavior in the owning module documentation or specification.

## Template Engine Build

- Use the full name `Arcadia Template Engine` when introducing the tool. After that, treat `template engine` as a synonym for `Arcadia Template Engine`.
- Build documentation with the repository's template engine unless local documentation already uses another checked-in mechanism.
- Treat `Tools/TemplateEngine` as the source of the Arcadia Template Engine. It provides the `${MyProjectName}.TemplateEngine` library and the `${MyProjectName}.TemplateEngine.CLI` executable.
- Wire generated documentation through `CMake/tools-template-engine.cmake` with `BeginTemplateEngine`, `OnTemplateEngine`, and `EndTemplateEngine`.
- Pass a `.te` template file, an output path under `.Website`, and zero or more environment files such as `website.env` to `OnTemplateEngine`.
- Use template includes such as `@{include("header.i")}` to compose pages from checked-in fragments. Template include paths must be absolute or relative to the Arcadia Template Engine process working directory; they are not relative to the file containing the include.
- Keep included fragments beside the document they support unless they are intentionally shared, but make their include paths valid for the template engine working directory used by CMake.
- Put generated documentation outputs under `.Website`; do not edit generated output as primary source.
- Rely on the template engine dependency file support for included fragments. If an included file is not tracked after a build, inspect the template include path rather than adding generated files manually.
- Each template depfile must describe the generated page as depending on every transitively included template. Input-to-input rules are not separate generated outputs and Ninja rejects them with "inputs may not also have inputs". Keep the real CLI/CMake Depfile regression's cold build, depfile reload, escaped-path and deepest-include incremental checks; rendering correct text alone does not validate dependency metadata.

## Documentation Diagrams And Static Assets

- Prefer separately maintained SVG source files for documentation diagrams instead of embedding large inline SVG blocks in HTML or template fragments.
- Register each SVG as a documentation resource with the existing CMake file-copy mechanism (`MyCopyFile` within the relevant `BeginTemplateEngine` / `EndTemplateEngine` group); do not invent an independent copier.
- Copy static assets alongside the generated HTML page, under its `.Website` subtree. Reference them with relative `<img src="...">` paths so locally generated pages and published pages resolve the same resources.
- Supply informative `alt` text and surrounding explanatory prose or a caption. Keep diagrams scalable and their source editable.
- Verify source-to-copy-to-HTML paths and the rendered page when a runnable documentation build is available.

## Tool Documentation Code Presentation

- Tool documentation pages use the `my-tool-documentation` class on the `<body>` element. Shared styling lives in `Documentation/tool-documentation-css.i` and is included by `Documentation/index.css.te`.
- Use `<code>` for inline commands, identifiers, filenames, arguments, and literal snippets embedded in prose. The shared stylesheet gives these fragments a subtle background.
- Use `<pre><code>...</code></pre>` for standalone commands, source examples, and multiline code. Do not use `<p><code>...</code></p>` to represent a standalone command: paragraphs do not preserve the intended block layout or spacing.
- Code blocks have consistent spacing above and below, a distinct background, and horizontal scrolling for long lines. Avoid tool-specific inline CSS or additional nested backgrounds that defeat this consistency.
- Rebuild the affected tool documentation and the shared website CSS (via `Arcadia.Website.Generate`) when checking the rendered page. Source fragments are authoritative; the `.Website` output is generated.

## Generated Website Policy

- Treat `.Website` as the generated website output directory.
- Keep `.Website` tracked when it represents the project's published documentation or preservation surface.
- Do not treat `.Website` like an ephemeral compiler build directory.
- Do not commit platform-specific binaries, object files, CMake build trees, logs, dependency caches, or other transient build artifacts.
- When changing documentation sources, update generated website output only when the task requires published-site changes or repository convention expects generated website output to stay in sync.
