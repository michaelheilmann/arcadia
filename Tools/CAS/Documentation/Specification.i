<section id="Specification">
  <h2>Specification</h2>
  <h3>Shapes and limits</h3>
  <ul>
    <li>Library matrices have immutable shapes and elements. A replacement,
    deletion or arithmetic operation returns a new result, leaving its
    inputs unchanged.</li>
    <li>Each dimension and the total number of entries are limited to
    65536. Matrix products also limit expanded term counts to 65536.
    The library supports zero dimensions where the operation permits them;
    standalone C generators require strictly positive dimensions.</li>
    <li>Determinants, minors, cofactors and adjugates require square
    matrices of order at most seven. The determinant of order zero is
    one; a determinant of order one is the sole entry. The empty dot
    product and sums over an empty inner dimension are zero.</li>
    <li>Expression emission and algebraic simplification bound recursive
    depth to 256 and expression visits to 262144 per traversal budget.
    A shape that fits the element limit may still exceed the expression
    budget.</li>
    <li>Position and direction generators require equal row and column
    counts of at least two.</li>
  </ul>
  <h3>Emission and arithmetic</h3>
  <p>The scalar emitter preserves the grouping represented by the expression
  tree, inserting parentheses as needed. The Cxx form uses
  <code>a[i][j]</code>; the Hll form uses <code>a[i,j]</code>.
  One-dimensional indices are identical in both forms. Matrix fragments
  use <code>matrix(...)</code>, with optional row delimiters; vector
  fragments use <code>vector(...)</code>. These fragments are not
  standalone C functions.</p>
  <p>Standalone functions use <code>double</code> arithmetic and C array
  parameters, with explicit assignments or a scalar return. Function
  names are <code>arcadia_cas_&lt;operation&gt;_&lt;rows&gt;_&lt;columns&gt;</code>
  (hyphens become underscores), except that matrix products include
  the inner dimension between rows and columns. Input arrays are read-only
  by convention, not const-qualified for C17 multidimensional array
  compatibility. Input arrays may overlap each other. The output array
  must not overlap any input array, even partially; in-place operations
  are unsupported.</p>
  <h3>Algebraic simplification</h3>
  <p>Explicit simplification applies zero and one identities and removes
  double negation. Division is only simplified for a literal denominator
  of one; there is no general cancellation or arbitrary constant folding.
  Algebraic identities are not strict IEEE floating-point identities:
  simplifying a multiplication by zero, for example, may remove a NaN
  or infinity operation, and signed zero may change. The ordinary
  standalone generators do not request algebraic simplification. The
  position and direction generators do so to specialize their fixed
  homogeneous coordinate. Generated code otherwise follows C floating-point
  semantics and the consuming compiler's options.</p>
  <h3>Failure behavior</h3>
  <p>Unsupported shapes, arguments and expansion limits use Arcadia status
  and jump-based error handling in the library. The CLI returns success
  for valid generation or help and failure for invalid invocations or
  failed generation/output. Detailed CLI diagnostics are not yet part of
  the current interface. The destination directory must exist.</p>
</section>
