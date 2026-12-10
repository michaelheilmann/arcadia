<section id="ConceptsAndTerms">
  <h2>Concepts and Terms</h2>
  <h3>Expressions and indexing</h3>
  <p>An expression is an immutable tree of constants (zero and one),
  symbolic variables, indexed variables, negation, addition, subtraction,
  multiplication and division. An expression describes a calculation;
  it does not evaluate arbitrary numerical input at generation time.
  The tree represents grouping, so separate parenthesis nodes are not
  required.</p>
  <p>A matrix is an immutable rectangular collection of expressions. A
  vector is represented in the library by a matrix with one column.
  Indices are zero-based. For a matrix with \(m\) rows and \(n\) columns,
  the symbolic element \((i,j)\) is normally <code>a[i][j]</code>, or
  <code>a[i,j]</code> in Hll fragment notation. A flattened matrix uses
  the row-major index \(i n + j\), for example <code>a[5]</code> for
  element (1,2) of a 2 by 3 matrix.</p>
  <h3>Matrix and vector operations</h3>
  <p>Addition, subtraction, component-wise multiplication and component-wise
  division operate on corresponding entries of equal-shaped matrices.
  Scalar multiplication multiplies every entry by the same scalar.
  Transposition exchanges rows and columns. A zero matrix contains only
  zero; a square identity matrix contains one on the diagonal and zero
  elsewhere.</p>
  <p>For \(A\) of shape \(m \times k\) and \(B\) of shape \(k \times n\),
  their matrix product has shape \(m \times n\), with entries</p>
  \[ (AB)_{ij}=\sum_{\ell=0}^{k-1} A_{i\ell} B_{\ell j}. \]
  <p>Matrix-vector multiplication is the corresponding product with a
  one-column matrix. The dot product of two vectors of equal length is
  the sum of corresponding component products.</p>
  <h3>Determinants, minors, cofactors and adjugates</h3>
  <p>The minor \(M_{ij}\) of a square matrix is the determinant of the
  matrix obtained by removing row \(i\) and column \(j\). The cofactor
  is \(C_{ij}=(-1)^{i+j}M_{ij}\). The cofactor matrix contains all
  cofactors; the adjugate is its transpose. The determinant is computed
  by cofactor expansion. The determinant of the empty square matrix
  is one.</p>
  <h3>Homogeneous coordinates</h3>
  <p>A position or direction in \(N-1\) dimensions is transformed by an
  \(N\times N\) matrix. The position generator appends a homogeneous
  coordinate of one; the direction generator appends zero:</p>
  \[
    p'_i = \sum_{j=0}^{N-2} A_{ij}p_j + A_{i,N-1},
    \qquad
    d'_i = \sum_{j=0}^{N-2} A_{ij}d_j .
  \]
  <p>All \(N\) output components are retained. The final matrix column is
  not read by the direction calculation; positions include that column.
  For an affine transformation this distinguishes points, which are
  translated, from directions, which are not.</p>
</section>
