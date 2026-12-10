<section id="ModuleInterface">
  <h2>Module Interface</h2>
  <h3>Command-line interface</h3>
  <pre><code>Arcadia.CAS.CLI --operation="name" --rows=m --columns=n [--inner=k] [--output="path"]
Arcadia.CAS.CLI --help</code></pre>
  <table>
    <thead><tr><th>Option</th><th>Contract</th></tr></thead>
    <tbody>
      <tr><td><code>--operation="name"</code></td><td>Required generator name.</td></tr>
      <tr><td><code>--rows=m</code></td><td>Required positive row count.</td></tr>
      <tr><td><code>--columns=n</code></td><td>Required positive column count (one for vector-only operations).</td></tr>
      <tr><td><code>--inner=k</code></td><td>Required for <code>multiply</code>; forbidden for other operations.</td></tr>
      <tr><td><code>--output="path"</code></td><td>Optional output file; otherwise use standard output.</td></tr>
      <tr><td><code>--help</code></td><td>Print usage successfully; must be used alone.</td></tr>
    </tbody>
  </table>
  <p>Options cannot be duplicated. String-valued arguments use double
  quotes in the application argument; the shell must preserve them.
  Dimensions must be decimal positive integers, subject to the limits
  described above.</p>
  <h3>Generators</h3>
  <table>
    <thead><tr><th>Operation</th><th>Rows, columns</th><th>Inputs</th><th>Result</th></tr></thead>
    <tbody>
      <tr><td><code>multiply</code></td><td>m, n; inner k</td><td>m × k and k × n matrices</td><td>m × n matrix</td></tr>
      <tr><td><code>add</code></td><td>m, n</td><td>Two m × n matrices</td><td>m × n matrix</td></tr>
      <tr><td><code>subtract</code></td><td>m, n</td><td>Two m × n matrices</td><td>m × n matrix</td></tr>
      <tr><td><code>scale</code></td><td>m, n</td><td>m × n matrix and scalar</td><td>m × n matrix</td></tr>
      <tr><td><code>transpose</code></td><td>m, n</td><td>m × n matrix</td><td>n × m matrix</td></tr>
      <tr><td><code>zero</code></td><td>m, n</td><td>None</td><td>m × n matrix</td></tr>
      <tr><td><code>identity</code></td><td>N, N</td><td>None</td><td>N × N matrix</td></tr>
      <tr><td><code>determinant</code></td><td>N, N</td><td>N × N matrix</td><td>Scalar return</td></tr>
      <tr><td><code>cofactor</code></td><td>N, N</td><td>N × N matrix</td><td>N × N cofactor matrix</td></tr>
      <tr><td><code>adjugate</code></td><td>N, N</td><td>N × N matrix</td><td>N × N adjugate</td></tr>
      <tr><td><code>matrix-vector</code></td><td>m, n</td><td>m × n matrix and n-vector</td><td>m-vector</td></tr>
      <tr><td><code>matrix-position</code></td><td>N, N (N ≥ 2)</td><td>N × N matrix and (N − 1)-vector</td><td>N-vector (implicit one)</td></tr>
      <tr><td><code>matrix-direction</code></td><td>N, N (N ≥ 2)</td><td>N × N matrix and (N − 1)-vector</td><td>N-vector (implicit zero)</td></tr>
      <tr><td><code>dot</code></td><td>n, 1</td><td>Two n-vectors</td><td>Scalar return</td></tr>
      <tr><td><code>vector-zero</code></td><td>n, 1</td><td>None</td><td>n-vector</td></tr>
      <tr><td><code>vector-add</code></td><td>n, 1</td><td>Two n-vectors</td><td>n-vector</td></tr>
      <tr><td><code>vector-subtract</code></td><td>n, 1</td><td>Two n-vectors</td><td>n-vector</td></tr>
      <tr><td><code>vector-scale</code></td><td>n, 1</td><td>n-vector and scalar</td><td>n-vector</td></tr>
      <tr><td><code>vector-multiply</code></td><td>n, 1</td><td>Two n-vectors</td><td>n-vector, component-wise</td></tr>
      <tr><td><code>vector-divide</code></td><td>n, 1</td><td>Two n-vectors</td><td>n-vector, component-wise</td></tr>
    </tbody>
  </table>
  <h3>Native library</h3>
  <p>Link the <code>Arcadia.CAS</code> target and include
  <code>Arcadia/CAS/Include.h</code>. The public object types are
  <code>Arcadia_CAS_Expression</code> and <code>Arcadia_CAS_Matrix</code>.
  Callers provide an Arcadia thread and root object arguments and results
  across calls that may collect. The usual Arcadia status and jump
  discipline applies.</p>
  <h4>Scalar expressions</h4>
  <p><code>createConstant</code> creates zero or one; <code>createVariable</code>
  and the index constructors create named symbolic operands. The unary
  constructor accepts the Negate kind and the binary constructor accepts
  Add, Subtract, Multiply and Divide. Accessors retrieve the corresponding
  fields of a node; use them only for the appropriate expression kind.
  The row accessor also retrieves the index of a one-dimensional indexed
  expression. Names used for C emission must be valid ASCII identifier
  spellings, and the caller must avoid reserved words or invalid bindings
  in the target scope.</p>
  <pre><code>typedef enum Arcadia_CAS_ExpressionKind {
  Arcadia_CAS_ExpressionKind_Zero = 0,
  Arcadia_CAS_ExpressionKind_One = 1,
  Arcadia_CAS_ExpressionKind_Variable = 2,
  Arcadia_CAS_ExpressionKind_Negate = 3,
  Arcadia_CAS_ExpressionKind_Add = 4,
  Arcadia_CAS_ExpressionKind_Subtract = 5,
  Arcadia_CAS_ExpressionKind_Multiply = 6,
  Arcadia_CAS_ExpressionKind_Divide = 7,
  Arcadia_CAS_ExpressionKind_Index1d = 8,
  Arcadia_CAS_ExpressionKind_Index2d = 9,
} Arcadia_CAS_ExpressionKind;</code></pre>
  <pre><code>Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createConstant
  (
    Arcadia_Thread* thread,
    Arcadia_BooleanValue one
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createVariable
  (
    Arcadia_Thread* thread,
    Arcadia_String* name
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createUnary
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_ExpressionKind kind,
    Arcadia_CAS_Expression* operand
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createBinary
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_ExpressionKind kind,
    Arcadia_CAS_Expression* left,
    Arcadia_CAS_Expression* right
  );

Arcadia_CAS_ExpressionKind
Arcadia_CAS_Expression_getKind
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_String*
Arcadia_CAS_Expression_getName
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_getOperand
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_getLeft
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_getRight
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createIndex1d
  (
    Arcadia_Thread* thread,
    Arcadia_String* name,
    Arcadia_SizeValue index
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Expression_createIndex2d
  (
    Arcadia_Thread* thread,
    Arcadia_String* name,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  );

Arcadia_SizeValue
Arcadia_CAS_Expression_getRow
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );

Arcadia_SizeValue
Arcadia_CAS_Expression_getColumn
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* self
  );</code></pre>
  <h4>Matrices and vectors</h4>
  <p>The symbolic constructors create either two-dimensional indexed
  matrices, flattened row-major matrices, or one-dimensional symbolic
  vectors. The zero and identity constructors create constant matrices.
  <code>withElement</code> replaces an element in a new matrix without
  mutating the original. Row/column deletion removes the indicated
  zero-based indices. Element access requires indices within the shape.
  The arithmetic and determinant functions implement the mathematical
  operations and shape rules described in the preceding sections.</p>
  <pre><code>Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createSymbolic
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns,
    Arcadia_String* name
  );

Arcadia_SizeValue
Arcadia_CAS_Matrix_getRows
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_SizeValue
Arcadia_CAS_Matrix_getColumns
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_getElement
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_multiply
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createZero
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createIdentity
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue size
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_add
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_subtract
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_multiplyScalar
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_CAS_Expression* scalar
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_transpose
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_simplify
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_deleteRow
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_deleteColumn
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue column
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_deleteRowColumn
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_determinant
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_minor
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_cofactor
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_cofactorMatrix
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_adjugate
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createSymbolicVector
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue size,
    Arcadia_String* name
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_multiplyElements
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_divideElements
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  );

Arcadia_CAS_Expression*
Arcadia_CAS_Matrix_dot
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_multiplyVector
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* left,
    Arcadia_CAS_Matrix* right
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_createSymbolicFlat
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns,
    Arcadia_String* name
  );

Arcadia_CAS_Matrix*
Arcadia_CAS_Matrix_withElement
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* self,
    Arcadia_SizeValue row,
    Arcadia_SizeValue column,
    Arcadia_CAS_Expression* element
  );</code></pre>
  <h4>Emission</h4>
  <p><code>emitExpression</code> selects Cxx indexing.
  <code>emitExpressionWithOptions</code>, <code>emitMatrix</code>, and
  <code>emitVector</code> return expression fragments.
  <code>emitFunction</code> emits a standalone function of the selected
  kind, and <code>emitMatrixProductFunction</code> handles rectangular
  matrix products. Both use the parameter and result contracts in the
  generator table.</p>
  <pre><code>typedef enum Arcadia_CAS_FunctionKind {
  Arcadia_CAS_FunctionKind_Add,
  Arcadia_CAS_FunctionKind_Subtract,
  Arcadia_CAS_FunctionKind_Scale,
  Arcadia_CAS_FunctionKind_Transpose,
  Arcadia_CAS_FunctionKind_Zero,
  Arcadia_CAS_FunctionKind_Identity,
  Arcadia_CAS_FunctionKind_Adjugate,
  Arcadia_CAS_FunctionKind_Cofactor,
  Arcadia_CAS_FunctionKind_Determinant,
  Arcadia_CAS_FunctionKind_MatrixVector,
  Arcadia_CAS_FunctionKind_Dot,
  Arcadia_CAS_FunctionKind_VectorMultiply,
  Arcadia_CAS_FunctionKind_VectorDivide,
  Arcadia_CAS_FunctionKind_VectorZero,
  Arcadia_CAS_FunctionKind_VectorAdd,
  Arcadia_CAS_FunctionKind_VectorSubtract,
  Arcadia_CAS_FunctionKind_VectorScale,
  Arcadia_CAS_FunctionKind_MatrixPosition,
  Arcadia_CAS_FunctionKind_MatrixDirection,
} Arcadia_CAS_FunctionKind;</code></pre>
  <pre><code>Arcadia_String*
Arcadia_CAS_emitExpression
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* expression
  );

Arcadia_String*
Arcadia_CAS_emitExpressionWithOptions
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* expression,
    Arcadia_BooleanValue cxxIndices
  );

Arcadia_String*
Arcadia_CAS_emitMatrix
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* matrix,
    Arcadia_BooleanValue cxxIndices,
    Arcadia_BooleanValue rowDelimiters
  );

Arcadia_String*
Arcadia_CAS_emitVector
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Matrix* vector,
    Arcadia_BooleanValue cxxIndices
  );

Arcadia_String*
Arcadia_CAS_emitMatrixProductFunction
  (
    Arcadia_Thread* thread,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue inner,
    Arcadia_SizeValue columns
  );

Arcadia_String*
Arcadia_CAS_emitFunction
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_FunctionKind kind,
    Arcadia_SizeValue rows,
    Arcadia_SizeValue columns
  );</code></pre>
  <h4>Simplification</h4>
  <p>The scalar simplifier and <code>Arcadia_CAS_Matrix_simplify</code>
  apply the opt-in algebraic rules described above.</p>
  <pre><code>Arcadia_CAS_Expression*
Arcadia_CAS_simplifyAlgebraic
  (
    Arcadia_Thread* thread,
    Arcadia_CAS_Expression* expression
  );</code></pre>
  <h3>Build and test targets</h3>
  <table>
    <thead><tr><th>Target</th><th>Purpose</th></tr></thead>
    <tbody>
      <tr><td><code>Arcadia.CAS</code></td><td>Native symbolic library.</td></tr>
      <tr><td><code>Arcadia.CAS.CLI</code></td><td>Standalone C generator.</td></tr>
      <tr><td><code>Arcadia.CAS.Tests</code></td><td>Native symbolic regression tests.</td></tr>
      <tr><td><code>Arcadia.CAS.Tests.GeneratedCode</code></td><td>Build-time generated C compilation and numerical regression tests.</td></tr>
      <tr><td><code>Arcadia.CAS.Tests.CLI</code></td><td>Command-line argument and output regression tests.</td></tr>
      <tr><td><code>Arcadia.CAS.BuildDocs</code></td><td>Generate this page with the Arcadia Template Engine.</td></tr>
      <tr><td><code>Arcadia.Website.Generate</code></td><td>Generate the website, including this page.</td></tr>
    </tbody>
  </table>
</section>
