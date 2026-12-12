<section>
  <h1 id="real-value-semantics">Floating-point value equality and hashing</h1>
  <p>For two operands of types <code>Arcadia.Real32</code> and <code>Arcadia.Real64</code>, equality of finite values is exact mathematical equality, independent of precision. Positive and negative zero compare equal. Infinities compare equal only if their signs match. All NaNs compare equal to each other, independent of sign, payload, precision, or quiet/signaling representation; no NaN equals a non-NaN. Inequality is the logical complement.</p>
  <p>Equal real values have equal hashes. Existing comparisons with Integer8, Integer16, Integer32, Natural8, Natural16 and Natural32 when the real is the left operand also have compatible hashes. Collisions between unequal values are permitted. Hash values are not a persistent representation. Hashing and comparison do not modify the stored value or its raw bit representation.</p>
  <p>Symmetric mixed integer/real equality, compatibility with arbitrary-precision integers, identity, ordering and arithmetic are outside this contract.</p>
</section>
