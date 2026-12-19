<section>
  <h1 id="numeric-value-semantics">Numeric Value Semantics</h1>
  <p>This contract applies to the twelve runtime numeric types: <code>Arcadia.Integer8</code>, <code>Arcadia.Integer16</code>, <code>Arcadia.Integer32</code>, <code>Arcadia.Integer64</code>, <code>Arcadia.Natural8</code>, <code>Arcadia.Natural16</code>, <code>Arcadia.Natural32</code>, <code>Arcadia.Natural64</code>, <code>Arcadia.Size</code>, <code>Arcadia.BigInteger</code>, <code>Arcadia.Real32</code>, and <code>Arcadia.Real64</code>. Boolean is not a numeric type and is never equal to a numeric value.</p>
  <section>
    <h1 id="fixed-width-integer-equality">Equality and inequality</h1>
    <p>Numeric equality is reflexive, symmetric and transitive. Finite operands compare equal if and only if they represent the same exact mathematical number, independent of their runtime types. No rounding, lossy conversion, arithmetic promotion, or operand mutation is permitted. An integer and a real compare equal only when the real is finite, integral, and represents that integer exactly, including integral magnitudes beyond 64 bits. Inequality is the logical complement of equality.</p>
    <p>Positive and negative zero are equal to each other and to integer zero. Infinities are equal only when their signs match. All NaNs are equal to each other, regardless of sign, payload, precision, or quiet/signaling representation. NaNs, infinities and nonintegral reals never equal integers.</p>
  </section>
  <section>
    <h1 id="real-value-semantics">Hashing</h1>
    <p>Equal numeric values must have equal hashes. Collisions between unequal values are permitted. Hashes remain stable within a process while the mathematical value is unchanged; their concrete representation and algorithm are not part of the public contract and need not be stable across processes, architectures, or versions. Numeric hashes must not be used as persistent representations.</p>
    <p>All numeric values, including NaNs, may serve as hash collection keys. A mutable BigInteger must not be modified while used as a key. Equality and hashing do not change the stored type or raw bit representation.</p>
  </section>
  <p>Fixed-width numeric comparison and hashing do not require heap allocation. Mixed BigInteger comparisons do not allocate temporary BigIntegers. Identity, ordering, arithmetic and conversion are separate operations and are not specified by this equality and hashing contract.</p>
</section>
