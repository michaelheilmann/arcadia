<section id="Introduction">
  <h2>Introduction</h2>
  <p>Arcadia CAS (Computer Algebra System) constructs symbolic expressions for
  fixed-dimension matrix and vector operations and emits C source code.
  It is a native Arcadia module, not a general-purpose numerical solver or
  a mathematical expression parser.</p>
  <h3>Build and generate C code</h3>
  <p>Use an external build tree configured according to the Arcadia build
  instructions. Build the command-line executable:</p>
  <pre><code>cmake --build ../Build --target Arcadia.CAS.CLI</code></pre>
  <p>For multi-configuration generators, add <code>--config Debug</code> or
  the desired configuration. The following POSIX-shell examples assume
  that the executable is on <code>PATH</code>. Single quotes preserve the
  inner double quotes required by the Arcadia command-line parser; adapt
  the quoting for other shells.</p>
  <pre><code>Arcadia.CAS.CLI --help
Arcadia.CAS.CLI '--operation="multiply"' --rows=2 --inner=3 --columns=4 '--output="Multiply.c"'</code></pre>
  <p>The second command generates a standalone C function for multiplying a
  2 by 3 matrix by a 3 by 4 matrix. Its declaration is:</p>
  <pre><code>void arcadia_cas_multiply_2_3_4(double a[2][3], double b[3][4],
                               double result[2][4]);</code></pre>
  <p>Compile the generated source as C17 and link it into the consuming
  program. Declare the function in the consumer before calling it.
  The generated function has no Arcadia runtime dependency.
  Provide separate storage for the result: the output array must not
  overlap either input array.</p>
  <h3>Generate a vector or transformation function</h3>
  <pre><code>Arcadia.CAS.CLI '--operation="vector-add"' --rows=3 --columns=1
Arcadia.CAS.CLI '--operation="matrix-position"' --rows=4 --columns=4 '--output="Position.c"'
Arcadia.CAS.CLI '--operation="matrix-direction"' --rows=4 --columns=4 '--output="Direction.c"'</code></pre>
  <p>Without <code>--output</code>, generated source is written to standard
  output. Position and direction transformations accept three explicit
  coordinates for a 4 by 4 matrix and write four homogeneous output
  coordinates. They do not perform perspective division.</p>
  <h3>Run the tests and build the documentation</h3>
  <pre><code>cmake --build ../Build --target Arcadia.CAS.Tests Arcadia.CAS.Tests.GeneratedCode Arcadia.CAS.Tests.CLI
ctest --test-dir ../Build -R "^Arcadia[.]CAS[.]" --output-on-failure
cmake --build ../Build --target Arcadia.CAS.BuildDocs
cmake --build ../Build --target Arcadia.Website.Generate</code></pre>
  <p>For a multi-configuration build, use the matching CTest configuration
  (for example <code>-C Debug</code>). Documentation sources live in
  <code>Tools/CAS/Documentation</code>. The generated page is
  <code>.Website/Arcadia/CAS/index.html</code>.</p>
</section>
