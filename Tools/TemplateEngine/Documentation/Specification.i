<section id="Specification">
  <h2>Specification</h2>
  <p>This section describes the behavior implemented by the current scanner,
  parser, evaluator, and CLI. Constructs identified as future work are not
  part of the current language.</p>

  <h3 id="TemplateLanguage">Template Language</h3>
  <p>A template is a sequence of ordinary UTF-8 text and directives. Ordinary
  text passes to the output unchanged. The current directives are:</p>
  <table>
    <thead><tr><th>Source spelling</th><th>Effect</th></tr></thead>
    <tbody>
      <tr><td><code>@@@@</code></td><td>Emit one literal <code>@@</code> character.</td></tr>
      <tr><td><code>@@{name}</code></td><td>Load the named environment variable and emit its string value.</td></tr>
      <tr><td><code>@@{procedure()}</code></td><td>Invoke a no-argument procedure and emit its result.</td></tr>
      <tr><td><code>@@{procedure("text")}</code></td><td>Invoke a procedure with one string-literal argument and emit its result.</td></tr>
    </tbody>
  </table>
  <p>In the invocation form, the parser accepts zero or more string-literal
  arguments separated by commas. A name without parentheses denotes a
  variable load; a name followed by parentheses denotes an invocation.
  Numeric arguments and user-authored procedure definitions are not currently
  supported by the parser. Whitespace and quoting must follow the accepted
  scanner grammar.</p>
  <p>An undefined variable, an attempt to invoke a non-procedure, a syntax
  error, or an invalid procedure argument causes evaluation to fail. Template
  content is evaluated from left to right; a failure prevents successful
  completion of the invocation.</p>

  <h3>Environment and name resolution</h3>
  <p>Each supplied environment file is parsed as an
  <a href="@{siteAddress}/specifications/data-definition-language">Arcadia DDL</a>
  value of type <em>Map</em>. Every entry value must be a DDL string.
  An absent environment file yields no user variables; built-in procedures
  remain available. Files are loaded in command-line order; names in later
  files shadow names in earlier files, which in turn shadow the default
  environment, including built-in procedures. Every supplied file must be valid.</p>
  <pre><code>{
  title : "Arcadia",
  description : "Template example",
}</code></pre>
  <p>Use <code>@@{title}</code> to insert the value of <code>title</code>.
  Invoking that string as <code>@@{title()}</code> is an error.</p>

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
  <p><code>include</code> is handled by the evaluator rather than registered as
  an ordinary environment procedure. Recursive includes, including indirect
  cycles, fail rather than producing infinite output. Example:</p>
  <pre><code>&lt;main&gt;
  @@{include("section.i")}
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
  <h3 id="HighLevelLanguage">High-level language (design specification)</h3>
  <p>This section specifies the agreed target behavior of the extended language.
  It is not a description of currently implemented features. The preceding
  sections describe the existing implementation. The language is initially
  implemented within the Template Engine; its computational core is intended
  to be reusable independently of template processing. Extraction into a
  separate module is deferred.</p>

  <h4>Lexical translation</h4>
  <p>Computational lexical translation shall reuse the
  <a href="@{siteAddress}/specifications/common-lexical-translations/index.html">Common Lexical Translations</a>
  specification, selecting and refining its productions rather than duplicating
  them. Template text is UTF-8. Computational names retain the existing ASCII
  letter or underscore initial character and ASCII letter, digit or underscore
  subsequent characters. Boolean literals are <code>true</code> and
  <code>false</code>; the void literal is <code>void</code>. Integer literals
  have arbitrary width; real literals and real arithmetic are excluded.
  Double-quoted strings reuse the applicable common string productions.
  Exact escape compatibility, integer lexical forms, reserved words,
  whitespace, comments and punctuation profiles require a final lexical grammar.
  In particular, <code>..</code> is a distinct concatenation token,
  not two member-access dots.</p>

  <h4 id="HighLevelLanguageGrammar">Formal lexical and syntactical productions (working grammar)</h4>
  <p>These productions refine the design above. Following PDL notation,
  quoted terminals denote literal symbols, juxtaposition denotes sequence,
  parentheses group alternatives, a vertical bar separates alternatives,
  and the suffixes *, + and ? denote zero or more, one or more, and zero
  or one occurrences. References beginning with Lexical. denote common
  lexical productions. This working grammar is for review, not a claim
  that the current scanner or parser accepts it.</p>

  <h5>Computational lexical translation</h5>
  <p>Decode UTF-8 into Unicode scalar values. Invalid input is a lexical
  error. In computational mode, whitespace, end-of-line words and comments
  separate tokens and are otherwise ignored. Line endings do not terminate
  statements; semicolons do. No special line continuation is needed.
  In template mode these characters remain literal text.</p>
  <pre><code>whiteSpace : Lexical.Whitespace
endOfLine : Lexical.EndOfLine
comment : Lexical.Comment
endOfInput : Lexical.EndOfInput
startOfInput : Lexical.StartOfInput
period : Lexical.Period
leftParenthesis : Lexical.LeftParenthesis
rightParenthesis : Lexical.RightParenthesis
leftCurlyBracket : Lexical.LeftCurlyBracket
rightCurlyBracket : Lexical.RightCurlyBracket
leftSquareBracket : Lexical.LeftSquareBracket
rightSquareBracket : Lexical.RightSquareBracket
colon : Lexical.Colon
comma : Lexical.Comma
booleanLiteral : Lexical.Boolean
voidLiteral : Lexical.Void
stringLiteral : Lexical.DoubleQuotedString
digit : Lexical.DecimalDigit
integerLiteral : digit+
name : (Lexical.Alphabetic | Lexical.Underscore)
       Lexical.NameSuffixCharacter*
keyword : 'var' | 'procedure' | 'return'
        | 'if' | 'else' | 'while' | 'for' | 'in'
        | 'break' | 'continue' | 'and' | 'or' | 'not'
operator : '+' | '-' | '*' | '/' | '%' | '..'
         | '&lt;' | '&lt;=' | '&gt;' | '&gt;=' | '==' | '!=' | '='
semicolon : ';'
word : whiteSpace | endOfLine | comment
     | booleanLiteral | voidLiteral | stringLiteral | integerLiteral
     | keyword | name | operator | semicolon
     | period | leftParenthesis | rightParenthesis
     | leftCurlyBracket | rightCurlyBracket
     | leftSquareBracket | rightSquareBracket | colon | comma
computationalInput : startOfInput word* endOfInput</code></pre>
  <p>Use longest matching tokens; classify a complete name spelling as a
  keyword or Boolean/Void literal only on an exact match. For example,
  <code>notable</code> remains a name. The name refinement permits an
  underscore-only name, as in PDL. The integer production selects the
  unsigned decimal portion of Lexical.IntegerNumber; the sign is an
  independent operator, not part of a token. Unary negation normalizes its
  result, including the minimum Integer64 value. Real and exponent forms
  are not accepted as numeric literals. A comment opener takes priority over
  a single solidus. String and comment contents do not trigger template
  mode transitions. The common double-quoted string decoding rules apply;
  compatibility of previously accepted raw control characters and escapes
  must be audited before switching the implementation.</p>

  <h5>Computational syntactical translation</h5>
  <pre><code>program : statement* endOfInput
statement : variableDeclaration | procedureDeclaration
          | assignmentStatement | expressionStatement | block
          | ifStatement | whileStatement | forStatement
          | breakStatement | continueStatement | returnStatement
variableDeclaration : 'var' name ('=' expression)? ';'
procedureDeclaration : 'procedure' name parameters block
parameters : '(' (name (',' name)*)? ')'
assignmentStatement : assignmentTarget '=' expression ';'
assignmentTarget : postfixExpression
expressionStatement : expression ';'
block : '{' statement* '}'
ifStatement : 'if' '(' expression ')' block
              ('else' (ifStatement | block))?
whileStatement : 'while' '(' expression ')' block
forStatement : 'for' '(' 'var' name 'in' expression ')' block
breakStatement : 'break' ';'
continueStatement : 'continue' ';'
returnStatement : 'return' expression? ';'

expression : disjunction
disjunction : conjunction ('or' conjunction)*
conjunction : equality ('and' equality)*
equality : relation (('==' | '!=') relation)?
relation : concatenation (('&lt;' | '&lt;=' | '&gt;' | '&gt;=') concatenation)?
concatenation : additive ('..' concatenation)?
additive : multiplicative (('+' | '-') multiplicative)*
multiplicative : unary (('*' | '/' | '%') unary)*
unary : ('-' | 'not') unary | postfixExpression
postfixExpression : primary postfixSuffix*
postfixSuffix : '(' arguments? ')' | '[' expression ']' | '.' name
arguments : expression (',' expression)*
primary : name | integerLiteral | stringLiteral
        | booleanLiteral | voidLiteral | '(' expression ')'
        | listLiteral | mapLiteral | procedureExpression
listLiteral : '[' arguments? ']'
mapLiteral : '{' (mapEntry (',' mapEntry)*)? '}'
mapEntry : expression ':' expression
procedureExpression : 'procedure' parameters block</code></pre>
  <p>The grammar is refined by syntactical constraints. An assignment target
  must be a name, an indexing expression or a member access; a bare
  invocation, literal or other computed value is not assignable.
  String elements are not writable. Named procedure declarations and
  anonymous procedure expressions are distinguished by the presence of a
  name after the procedure keyword. At statement start an opening curly
  bracket selects a block, not a map expression; a map expression statement
  may be parenthesized. Parameter names must be distinct. Return and loop
  control must satisfy the enclosing-procedure and loop rules above.
  The parser must reject incomplete input rather than accept a partial AST.</p>
  <p>New syntax decisions proposed here for review are mandatory comma
  separators without trailing commas, expression-valued map keys checked
  at runtime as strings, and block priority at statement start. Legacy
  directive argument parsing may retain its existing permissive behavior
  in compatibility mode until consumer migration is verified.
  Evaluation order for assignment targets and collection construction,
  duplicate map literal keys and keyword compatibility require confirmation.</p>

  <h5>Template syntactical translation</h5>
  <p>Template mode produces literal text, an escaped at sign, an expression
  directive opening or a computational region opening. The intended
  abstract parser interface is:</p>
  <pre><code>templateInput : startOfInput templateProgram endOfInput
templateProgram : /* computational statement stream with emission nodes */
literalEmission : templateText | '@@@@'
expressionEmission : '@@(' expression ')'
legacyEmission : '@@{' legacyExpression '}'
legacyExpression : name ('(' legacyArguments? ')')?
legacyArguments : stringLiteral (',' stringLiteral)*
regionOpening : '@@{'
regionClosing : '}'</code></pre>
  <p>The last two productions identify delimiters, not a complete grammar
  for region boundaries. The parser, not the scanner alone, controls mode
  changes. Literal text and expression directives contribute emission
  statements to the computational stream. Region contents contribute
  ordinary computational tokens; a block may span regions. The intended
  example below must be accepted without a separate template loop.</p>
  <pre><code>@@{for (var e in l) {}
&lt;p&gt;@@(e)&lt;/p&gt;
@@{}}</code></pre>
  <p>A deterministic region-termination rule is still required: a closing
  curly bracket at a computational statement boundary may be either a
  block terminator or a region terminator. For example, an empty block
  followed by a region close and a block containing literal text beginning
  with a curly bracket may share a source spelling. Parser-controlled
  switching is the implementation mechanism, not by itself a complete
  disambiguation rule. No extra delimiters or line-sensitive rule are
  adopted here. The exact region grammar and compatibility handling of
  legacy expression directives remain open. The computational productions
  above do not depend on resolving this template-specific issue.</p>

  <h4>Values and types</h4>
  <p>The language is dynamically typed and uses Arcadia runtime values.
  Bindings have no declared type; values retain their types. There is no
  general implicit coercion. Initial language types are Void, Boolean,
  Integer (represented by Integer64 or BigInteger), String, List, Map and
  Procedure. Native object interoperability and other runtime value categories
  require a separately defined boundary contract. Real values are deferred.</p>
  <p>Void is a genuine value, distinct from an absent binding. Booleans are
  required for conditions and logical operands; integers, strings, collections
  and Void do not acquire implicit truth values. Logical conjunction and
  disjunction short-circuit; negation requires a Boolean. Each evaluated
  logical operand must be Boolean.</p>

  <h4>Integer operations</h4>
  <p>Integer literals and arithmetic results use Integer64 when their
  mathematical value is in the signed 64-bit range, and BigInteger otherwise.
  Addition, subtraction, multiplication and negation compute exact integer
  results subject to available resources. Division truncates toward zero.
  For a nonzero divisor b, quotient q and remainder r satisfy
  <code>a = q * b + r</code> and <code>abs(r) &lt; abs(b)</code>;
  a nonzero remainder has the sign of a. Division and remainder by zero
  fail. Mixed Integer64 and BigInteger operands are supported without
  explicit conversion. Other operand types are errors.</p>
  <table>
    <thead><tr><th>Expression</th><th>Result</th></tr></thead>
    <tbody>
      <tr><td><code>9223372036854775807 + 1</code></td><td>BigInteger 9223372036854775808</td></tr>
      <tr><td><code>9223372036854775808 - 1</code></td><td>Integer64 9223372036854775807</td></tr>
      <tr><td><code>-9223372036854775808</code></td><td>Integer64 minimum</td></tr>
      <tr><td><code>-7 / 3</code></td><td>-2</td></tr>
      <tr><td><code>-7 % 3</code></td><td>-1</td></tr>
    </tbody>
  </table>

  <h4>Equality, ordering and strings</h4>
  <p>Equality is defined for all initial language values. Integers compare
  mathematically regardless of representation, Booleans by value, Strings
  by contents, Void equals Void, and Lists, Maps and Procedures compare by
  identity. Different language types compare unequal. Ordering is defined
  only for two integers (numerical order) or two strings (lexicographical
  Unicode code point order, independent of locale). Unsupported ordering
  is a type error.</p>
  <p>Strings are immutable. The binary operator <code>..</code> concatenates
  two strings and produces a string. The operator <code>+</code> performs
  integer addition only. Mixed-type concatenation is an error. String length,
  indexing and substring ranges count Unicode code points, not UTF-8 bytes.
  There is no implicit normalization. Indexing yields a one-code-point string.
  Indices are zero-based integers; negative or out-of-range indices fail.
  A range is half-open, with valid bounds
  <code>0 &lt;= start &lt;= end &lt;= length</code>. Empty ranges are
  permitted; invalid ranges fail rather than being clamped.
  Explicit conversions are permitted; invalid conversions fail. Concrete
  conversion procedure names and accepted input formats remain to be specified.</p>

  <h4>Collections and member access</h4>
  <p>Lists and Maps are mutable heterogeneous reference types. Assignment
  copies the reference, not the collection. Lists support length, indexing,
  replacement, insertion and removal; Void is an ordinary list element.
  List indices follow the same bounds rules as string indices.
  Maps initially accept only string keys. Missing entries yield Void;
  assigning Void to an entry removes it. Void is not a valid key.
  Named member access <code>m.name</code> is equivalent to
  <code>m["name"]</code> for reading and assignment. There is no implicit
  method fallback on maps. Collection operations are initially ordinary
  procedures. Native object member access and receiver conventions are
  deferred to their separate design. Collection literal grammar and exact
  procedure signatures remain to be finalized.</p>

  <h4>Expressions and evaluation</h4>
  <p>Operands are evaluated once, from left to right, except where
  short-circuiting skips an operand. Invocation evaluates its target first,
  then its arguments in source order. Parentheses override grouping.
  The following working operator grammar is ordered from highest to lowest
  precedence. Assignment is a statement, not an expression.</p>
  <table>
    <thead><tr><th>Operators</th><th>Associativity</th></tr></thead>
    <tbody>
      <tr><td><code>() [] .</code></td><td>Left (postfix)</td></tr>
      <tr><td><code>- not</code></td><td>Right (unary)</td></tr>
      <tr><td><code>* / %</code></td><td>Left</td></tr>
      <tr><td><code>+ -</code></td><td>Left</td></tr>
      <tr><td><code>..</code></td><td>Right</td></tr>
      <tr><td><code>&lt; &lt;= &gt; &gt;=</code></td><td>Non-associative</td></tr>
      <tr><td><code>== !=</code></td><td>Non-associative</td></tr>
      <tr><td><code>and</code></td><td>Left, short-circuit</td></tr>
      <tr><td><code>or</code></td><td>Left, short-circuit</td></tr>
    </tbody>
  </table>
  <p>Associativity determines grouping, not operand evaluation order.
  For example, <code>a .. b .. c</code> groups as
  <code>a .. (b .. c)</code> but evaluates a, b and c in that order.
  A chained relational expression such as <code>a &lt; b &lt; c</code>
  is invalid without explicit grouping.</p>

  <h4>Bindings and lexical visibility</h4>
  <p>A declaration creates a distinct binding in the current environment.
  Redeclaration in the same environment is an error; shadowing an enclosing
  binding is allowed. A binding always contains a value. There is no
  uninitialized state. A declaration first introduces a binding containing
  Void, then evaluates an optional initializer with that binding visible,
  and assigns the result. Without an initializer the value remains Void.
  Assignment modifies an existing visible binding without conversion or
  changing its identity; it never declares a name. Undefined lookup or
  assignment fails. Assigning Void does not remove a binding.</p>
  <p>Declarations execute sequentially, without implicit hoisting. A procedure
  captures the binding identities visible when it is created. Subsequent
  declarations are not implicitly visible to that procedure; mutations to
  captured bindings are visible. A named procedure declaration introduces its
  own Void-valued binding before creating and assigning its closure, enabling
  self-recursion. Mutual recursion is supported through prior variable
  declarations and subsequent assignments, without special forward-declaration
  machinery.</p>
  <pre><code>var even;
var odd;
even = procedure(n) {
  if (n == 0) { return true; }
  return odd(n - 1);
};
odd = procedure(n) {
  if (n == 0) { return false; }
  return even(n - 1);
};</code></pre>
  <p>The syntax in examples illustrates the working design, pending the
  complete syntactical grammar.</p>

  <h4>Procedures and statements</h4>
  <p>Procedures are first-class values. Named declarations and anonymous
  procedure expressions are supported. Any procedure-valued expression may
  be invoked; invoking another value fails. Interpreted procedures initially
  have fixed arity and unique parameter names. Each invocation introduces
  fresh parameter bindings. Arguments are passed by value, preserving
  reference identity for reference values. Argument count mismatch fails.
  Every successful invocation produces exactly one value. A bare return or
  falling off the procedure body yields Void. Return with an expression
  yields that value. Return outside a procedure is invalid.</p>
  <p>Statements include variable and procedure declarations, assignments,
  expression statements (discarding the result), blocks, if/else, while,
  collection iteration, break, continue and return. The working syntax uses
  semicolons for simple statements and braces for block bodies. Blocks
  introduce nested lexical environments and execute statements sequentially.
  Conditional branches require Boolean conditions and execute only the
  selected branch. A while loop tests its condition before each iteration.
  Each loop-body execution introduces a fresh environment. Break and continue
  target the nearest lexically enclosing loop in the current procedure;
  neither crosses an invocation boundary. They are invalid outside a loop.
  Scope restoration applies on normal and abrupt exits, including errors.</p>
  <p>Collection iteration evaluates its collection expression once and
  takes a shallow snapshot: list values in ascending index order, or map
  keys in unspecified order. Subsequent collection mutation does not alter
  that iteration sequence. Each iteration has a fresh binding for its
  iteration variable. Reference values are shared, not deep copied.
  Non-collection iteration fails. Custom iterators, optional and variadic
  interpreted parameters and language-level exception handling are deferred.</p>

  <h4>Template hosting</h4>
  <p>A template is a computational program with conveniences for emission.
  Literal template text T is conceptually equivalent to
  <code>emit(T);</code>, with T a string literal value preserving the
  original text. The escaped at sign emits one at sign. Computational
  control flow applies equally to literal text, expression emission and
  inclusion. The parser controls the scanner's template and computational
  lexical modes, retaining computational context across transitions.
  Literal text is translated directly to AST emission nodes rather than
  generated source text that must be reparsed.</p>
  <pre><code>@@{for (var e in l) {}
&lt;p&gt;@@(e)&lt;/p&gt;
@@{}}</code></pre>
  <p>This example illustrates the intended template syntax, conceptually
  equivalent to the following program:</p>
  <pre><code>for (var e in l) {
  emit("\n&lt;p&gt;");
  emit(e);
  emit("&lt;/p&gt;\n");
}</code></pre>
  <p>The intended statement regions retain <code>@@{...}</code>, with
  <code>@@(expression)</code> as an expression-emission form and existing
  expression directives preserved for compatibility. The exact grammar
  distinguishing computational closing braces from region terminators
  remains to be formalized. Neither additional delimiters nor line-oriented
  regions are part of the current design direction.</p>
  <p>Proposed default emission is verbatim String contents, canonical
  decimal Integer text, Boolean true or false, and no text for Void.
  Other values require explicit conversion. Generic emission does not
  automatically HTML-escape text. The exact intrinsic versus ordinary
  procedure distinction and shadowing of explicit emit remain open.</p>
  <p>An included template executes against the same output destination and
  a fresh nested environment of the including environment, permitting
  access to visible bindings and assignment to them while isolating local
  declarations. Literal whitespace surrounding inclusion is emitted normally,
  including on each loop iteration. Existing path, recursion and dependency
  behavior must be preserved unless explicitly revised. Include control
  transfer boundaries and its concrete invocation contract remain open.</p>

  <h4 id="HighLevelLanguageStandardProcedures">Standard procedures (proposed contracts)</h4>
  <p>The following contracts are proposed for review. Type annotations in
  signatures describe the accepted argument and result categories; they
  are specification notation, not new language syntax. Value denotes any
  supported language value, and Integer denotes the mathematical integer
  domain described above. All procedures have the listed arity. An invalid
  argument count, type, range or conversion causes a runtime error.
  Mutating procedures return Void unless otherwise specified. These are
  ordinary procedure values, not keywords or implicitly resolved methods.</p>

  <h5>Core conversions and strings</h5>
  <table>
    <thead><tr><th>Signature</th><th>Contract</th></tr></thead>
    <tbody>
      <tr><td><code>string(value: String | Integer | Boolean): String</code></td><td>Return a string unchanged, an integer in canonical decimal notation, or the exact lowercase spelling true or false.</td></tr>
      <tr><td><code>integer(value: String | Integer): Integer</code></td><td>Return the normalized mathematical integer. Parse a string according to the conversion grammar below.</td></tr>
      <tr><td><code>boolean(value: String | Boolean): Boolean</code></td><td>Return a Boolean unchanged, or parse exactly true or false; other strings fail.</td></tr>
      <tr><td><code>length(value: String | List | Map): Integer</code></td><td>Count Unicode code points, list elements, or present map entries, respectively.</td></tr>
      <tr><td><code>substring(value: String, start: Integer, end: Integer): String</code></td><td>Return the half-open code point range; require 0 &lt;= start &lt;= end &lt;= length(value).</td></tr>
    </tbody>
  </table>
  <p>Canonical decimal notation uses ASCII digits, no leading zeros except
  for zero itself, and a minus sign only for negative values.
  Integer conversion accepts the entire decoded string, with an optional
  ASCII sign followed by one or more ASCII decimal digits:</p>
  <pre><code>integerConversionInput : ('+' | '-')? Lexical.DecimalDigit+ endOfInput</code></pre>
  <p>Leading zeros are permitted on input. No whitespace trimming, radix
  prefixes, digit separators, fractional or exponent forms are accepted.
  The result is normalized to Integer64 or BigInteger. Boolean conversion
  is case-sensitive and does not trim whitespace. Void, collections and
  procedures have no default string conversion; emitting Void is a
  separate hosting operation. No implicit conversions are introduced.</p>
  <table>
    <thead><tr><th>Example</th><th>Result</th></tr></thead>
    <tbody>
      <tr><td><code>integer("-00042")</code></td><td>-42</td></tr>
      <tr><td><code>integer("9223372036854775808")</code></td><td>BigInteger 9223372036854775808</td></tr>
      <tr><td><code>integer(" 42")</code></td><td>Error</td></tr>
      <tr><td><code>string(true)</code></td><td>"true"</td></tr>
      <tr><td><code>boolean("False")</code></td><td>Error</td></tr>
      <tr><td><code>length("A😀")</code></td><td>2</td></tr>
      <tr><td><code>substring("A😀", 1, 2)</code></td><td>"😀"</td></tr>
    </tbody>
  </table>

  <h5>Collection procedures</h5>
  <table>
    <thead><tr><th>Signature</th><th>Contract</th></tr></thead>
    <tbody>
      <tr><td><code>append(list: List, value: Value): Void</code></td><td>Insert at the end of the list.</td></tr>
      <tr><td><code>insert(list: List, index: Integer, value: Value): Void</code></td><td>Insert before the indicated index, allowing index equal to length for append.</td></tr>
      <tr><td><code>remove(list: List, index: Integer): Void</code></td><td>Remove one existing element, shifting later elements down.</td></tr>
      <tr><td><code>remove(map: Map, key: String): Void</code></td><td>Remove the entry if present; otherwise do nothing.</td></tr>
      <tr><td><code>keys(map: Map): List</code></td><td>Return a fresh shallow snapshot of present keys in unspecified order.</td></tr>
      <tr><td><code>values(map: Map): List</code></td><td>Return a fresh shallow snapshot of present values in unspecified order.</td></tr>
    </tbody>
  </table>
  <p>The two remove signatures describe one procedure dispatching by
  argument type. List insertion requires 0 &lt;= index &lt;= length;
  removal and indexed replacement require 0 &lt;= index &lt; length.
  Check mathematical indices before converting to runtime size values;
  never truncate an oversized integer. Void is an ordinary list element.
  Map removal is equivalent to assigning Void to the key. Map snapshots
  are independent collections but retain reference-valued elements.
  Separate calls to keys and values do not promise corresponding order.
  Indexed assignment supplies replacement; no additional set procedure
  is required initially. Map presence may be tested by comparing lookup
  with Void, since a present map entry cannot contain Void.</p>
  <p>The current Arcadia List interface exposes get, insert and remove,
  including typed Void insertion declarations, but no replacement
  operation. The implementation must provide replacement with the agreed
  semantics rather than silently assume such an API exists. Verify actual
  runtime behavior and resource-error handling before implementation.
  The Map interface already exposes key and value snapshots.</p>

  <h5>Template hosting procedures</h5>
  <table>
    <thead><tr><th>Signature</th><th>Contract</th></tr></thead>
    <tbody>
      <tr><td><code>emit(value: Value): Void</code></td><td>Append verbatim string contents, canonical decimal integer text, lowercase Boolean text, or nothing for Void. Other types fail.</td></tr>
      <tr><td><code>include(path: String): Void</code></td><td>Execute the referenced template in a fresh nested environment, writing to the current output destination. Preserve current path resolution, cycle detection and dependency tracking.</td></tr>
    </tbody>
  </table>
  <p>These procedures belong to the template host, not the reusable
  computational core. The proposed implicit emission operation is
  intrinsic: rebinding the ordinary name emit cannot suppress literal
  template text or expression emission. Explicit calls to emit use
  ordinary lexical lookup. The include contract requires access to the
  current invocation environment and output context; an ordinary native
  function pointer alone does not establish how that context is supplied.
  Preserve existing include behavior during migration. The existing
  date procedures retain their names, zero argument count, UTC behavior
  and observable output. Their native integer return representations
  require the native boundary policy described below.</p>
  <p>Neither generic emission nor string conversion performs HTML escaping.
  Context-specific escaping and the definition/reference facility belong
  to the documentation hosting extension, not the core language.
  The reference facility's exact signatures, registration, forward
  resolution and cross-document lifecycle are governed by its separate
  design task. Do not prescribe def or ref signatures here before that
  contract is agreed.</p>

  <h4>Interpreter execution model</h4>
  <p>The initial implementation is a direct AST interpreter. It uses
  Environment and Binding abstractions rather than a separate Scope object.
  A managed heap Binding contains an Arcadia_Value. A hierarchy of active
  nested block environments shares a hash table mapping names to non-void
  binding references. This is necessary because Arcadia_HashMap removes an
  entry when its value is Void. Entering a block does not allocate another
  table. Environment-local restoration records track previous visible bindings
  and restore them on exit. Shared bindings must not contain mutable
  table-specific restoration metadata.</p>
  <p>Creating an interpreted procedure initially captures all currently
  visible bindings by reference. A fresh root environment and name table
  are established per invocation, populated with captured references and
  fresh parameter bindings. Caller locals do not become visible merely
  because the caller is active. Recursive invocations have independent
  locals. Multiple closures may share the same binding and observe its
  mutations. Leaving an environment removes active visibility but does not
  destroy a binding still reachable through a closure. Garbage collection
  manages lifetime; open and closed stack upvalues are deferred.</p>
  <p>Expected name lookup and assignment are constant time, declaration
  amortized constant time, block entry constant time, and block exit linear
  in declarations introduced in that block. Invocation table construction
  is linear in captured bindings and parameters. These are implementation
  properties, not additional observable language semantics.</p>

  <h4>Native invocation and hosting boundaries</h4>
  <p>A unified invocation operation dispatches between native and interpreted
  procedures and returns exactly one value on success. Native hosts may
  invoke interpreted procedures, including callbacks. The existing Arcadia
  foreign procedure ABI is retained: the thread value stack contains
  arguments in source order followed by a Natural8 argument count; the
  callee consumes count and arguments and leaves one result on success.
  The caller cleans residual invocation values on failure. The interpreter
  restores caller environment and execution context on normal and error
  exits and keeps live values reachable across garbage collection and
  nested callbacks. Stack corruption must not trigger unsigned cleanup
  underflow. The concrete dispatcher API, argument limit and native value
  conversion policy remain to be finalized. No new native ABI is required.</p>

  <h4>Compatibility and remaining specification work</h4>
  <p>The existing documented template behavior remains the compatibility
  baseline, including legacy directives, DDL string environments, built-in
  date procedures, include dependency tracking and CLI failure behavior.
  Complete the common lexical profile, formal syntactical productions,
  delimiter disambiguation, literal and conversion syntax, collection APIs,
  emission contract, native value boundary and diagnostics before declaring
  the language specification complete. Verify existing template consumers,
  runtime API capabilities and documentation generation. Implementation is
  incremental: the definition/reference facility is the first practical
  documentation use case and need not await unrelated language extensions.</p>
</section>
