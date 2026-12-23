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
- Use template includes such as `<@ include("header.i"); @>` to compose pages from checked-in fragments. Template include paths must be absolute or relative to the Arcadia Template Engine process working directory; they are not relative to the file containing the include.
- Keep included fragments beside the document they support unless they are intentionally shared, but make their include paths valid for the template engine working directory used by CMake.
- Put generated documentation outputs under `.Website`; do not edit generated output as primary source.
- Rely on the template engine dependency file support for included fragments. If an included file is not tracked after a build, inspect the template include path rather than adding generated files manually.
- Each template depfile must describe the generated page as depending on every transitively included template. Input-to-input rules are not separate generated outputs and Ninja rejects them with "inputs may not also have inputs". Keep the real CLI/CMake Depfile regression's cold build, depfile reload, escaped-path and deepest-include incremental checks; rendering correct text alone does not validate dependency metadata.

## Documentation Template And Styling Architecture

- These rules apply repository-wide to generated website documentation, including pages under `Documentation/` and documentation maintained within individual modules. Scoped guidance may refine these rules for specialized content but must not duplicate or undermine them.
- Treat HTML and CSS templates (`.html.te`, `.css.te`) and their reusable include fragments as authoritative sources. Use the Arcadia Template Engine and existing CMake integration; do not edit generated HTML or CSS as primary source.
- Maximize HTML and CSS code sharing across pages, document types, and modules. Inspect existing shared infrastructure before adding markup, selectors, stylesheets, or templates. Reuse shared fragments and parameterize them where supported by the template engine. Place reusable functionality in its appropriate shared owner, not in the first module that needs it.
- Avoid unnecessary duplication in both template sources and generated output. Keep shared template dependencies explicit, acyclic, and deterministically ordered.
- Maintain a coherent, systematically organized CSS architecture. Distinguish design tokens, foundational styles, layout primitives, reusable components, and genuinely specialized styles; each stylesheet and fragment must have a clear responsibility. Group related rules and use predictable ordering, semantic selector names, and low specificity.
- Define shared visual properties centrally; use template-level composition and CSS custom properties as appropriate to generation-time and browser-runtime requirements. Do not duplicate token values in instruction files.
- Prefer shared stylesheets and components over inline styles, arbitrary page/module-specific selectors, or override chains. Allow specialized styling only when justified by the content or technical requirements; document its rationale and ownership in the task issue. Existing local styling is not a precedent for adding duplication. Remove redundant, obsolete, and superseded rules when refactoring.
- Maintain a common visual identity across the website: share typography, colors, spacing, navigation, headers, footers, tables, code presentation, and layout components where applicable. Implement responsive behavior and accessibility in shared infrastructure whenever possible. Preserve specialized presentation needed for formal grammars, mathematics, and module interfaces.
- Prefer native HTML and CSS and existing template engine capabilities; do not introduce unnecessary external frameworks or preprocessing dependencies.
- Review changes for opportunities to reuse or consolidate existing HTML and CSS. Verify affected shared consumers, including module documentation, using the existing website generation infrastructure. Check desktop, tablet, and mobile layouts, keyboard navigation, accessibility, links, canonical URLs, stable anchors, mathematical notation, code examples, and existing offline readability as applicable. Record actual checks and limitations; preserve existing scoped visual-review requirements.

## Shared Documentation Class Index

- Use descriptive lowercase kebab-case for new reusable classes. Do not introduce a namespace prefix without a concrete need. Preserve existing class names during unrelated edits.
- Consult this index and the owning shared stylesheet before creating a component. Extend the index whenever a reusable class is added or its contract changes. This is a usage index, not a duplicate of CSS declarations.

| Class | Owner | Use |
| --- | --- | --- |
| `data-table` | `Documentation/content-css.i` (shared `index.css`) | Apply to native tables presenting structured data, such as status codes, operation results, or configuration options. Use `thead`, `tbody`, and appropriate `th` scope attributes; allow text to wrap. Do not use for layout. |
| `definition-list` | `Documentation/content-css.i` (shared `index.css`) | Apply to a native `dl` for named concepts, glossary terms, and their descriptions. Use direct `dt` and `dd` children; do not use it for ordinary bullet lists or page layout. |
| `my-content-page-1` | `Documentation/page-layout-css.i`, `Documentation/content-css.i` | Apply to the body of a standard documentation content page. |
| `contents-panel` | `Documentation/content-css.i` | Apply to a `details` element for a collapsible contents navigation panel on a content page. |
| `my-tool-documentation` | `Documentation/tool-documentation-css.i` | Apply to the body of tool documentation pages; see Tool Documentation Code Presentation below. |
| `cxx entity` | `Documentation/cxx-doc.css.te` | Apply both classes to a section documenting a C/C++ entity. |
| `cxx parameters`, `cxx errors`, `cxx remarks`, `cxx enumeration-elements`, `cxx return-value`, `cxx success-condition` | `Documentation/cxx-doc.css.te` | Apply the corresponding pair of classes to an entity's interface subsection according to its semantic role. |

Example:

```html
<dl class="definition-list">
  <dt>Term</dt>
  <dd>Definition of the term.</dd>
</dl>
```

## Documentation Diagrams And Static Assets

- Actively use explanatory illustrations throughout repository documentation when they improve reader understanding. When authoring or revising documentation, consider diagrams, annotated examples, plots, screenshots, and other relevant images as part of the content, not merely decoration or optional polish.
- Prefer visual explanations for structures, relationships, state transitions, data and control flow, spatial concepts, and algorithms where prose alone is harder to follow. Place illustrations near the material they explain, keep them accurate as the material evolves, and distinguish implemented behavior from proposals. In specifications, illustrations supplement rather than replace normative text and formal productions.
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
