<section class="cxx entity procedure">
  <h1 id="Arcadia_safeMultiply%2a">Arcadia_safeMultiply*</h1>
  <my-signature><code>
  Arcadia_BooleanValue<br>
  Arcadia_safeMultiply<my-mv>Suffix</my-mv><br>
  &nbsp;(<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv> a,<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv> b,<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv>* result<br>
  &nbsp;)
  </code></my-signature>
  <my-summary>Compute a checked fixed-width multiplication.</my-summary>
<p>The public functions are declared by <code>Arcadia/Ring1/Include.h</code>. Replace <my-mv>Suffix</my-mv> with a supported type suffix below; <my-mv>Type</my-mv> denotes its matching C value type.</p>
  <table>
    <tr><th>Suffix</th><th>Type</th></tr>
    <tr><td><code>Integer8Value</code></td><td><code>Arcadia_Integer8Value</code></td></tr>
    <tr><td><code>Integer16Value</code></td><td><code>Arcadia_Integer16Value</code></td></tr>
    <tr><td><code>Integer32Value</code></td><td><code>Arcadia_Integer32Value</code></td></tr>
    <tr><td><code>Integer64Value</code></td><td><code>Arcadia_Integer64Value</code></td></tr>
    <tr><td><code>Natural8Value</code></td><td><code>Arcadia_Natural8Value</code></td></tr>
    <tr><td><code>Natural16Value</code></td><td><code>Arcadia_Natural16Value</code></td></tr>
    <tr><td><code>Natural32Value</code></td><td><code>Arcadia_Natural32Value</code></td></tr>
    <tr><td><code>Natural64Value</code></td><td><code>Arcadia_Natural64Value</code></td></tr>
    <tr><td><code>SizeValue</code></td><td><code>Arcadia_SizeValue</code></td></tr>
  </table>
  <p>Calculate <code>a * b</code>. Return <code>Arcadia_BooleanValue_True</code> and write the result through <code>result</code> when it is representable in <my-mv>Type</my-mv>. If it overflows, return <code>Arcadia_BooleanValue_False</code> without modifying <code>*result</code>.</p>
  <p><code>a</code> and <code>b</code> are input values. <code>result</code> must point to a valid, writable <my-mv>Type</my-mv> object; passing <code>NULL</code> violates the precondition. These functions do not take a thread parameter and do not signal overflow through the thread status.</p>
</section>

<section class="cxx entity procedure">
  <h1 id="Arcadia_safeMultiplyFull%2a">Arcadia_safeMultiplyFull*</h1>
  <my-summary>Compute a full-width fixed-width-operand product in separate high and low words.</my-summary>
<p>The public functions are declared by <code>Arcadia/Ring1/Include.h</code>. Replace <my-mv>Suffix</my-mv> with a supported type suffix below; <my-mv>Type</my-mv> denotes its matching C value type.</p>
  <table>
    <tr><th>Suffix</th><th>Type</th></tr>
    <tr><td><code>Integer8Value</code></td><td><code>Arcadia_Integer8Value</code></td></tr>
    <tr><td><code>Integer16Value</code></td><td><code>Arcadia_Integer16Value</code></td></tr>
    <tr><td><code>Integer32Value</code></td><td><code>Arcadia_Integer32Value</code></td></tr>
    <tr><td><code>Integer64Value</code></td><td><code>Arcadia_Integer64Value</code></td></tr>
    <tr><td><code>Natural8Value</code></td><td><code>Arcadia_Natural8Value</code></td></tr>
    <tr><td><code>Natural16Value</code></td><td><code>Arcadia_Natural16Value</code></td></tr>
    <tr><td><code>Natural32Value</code></td><td><code>Arcadia_Natural32Value</code></td></tr>
    <tr><td><code>Natural64Value</code></td><td><code>Arcadia_Natural64Value</code></td></tr>
    <tr><td><code>SizeValue</code></td><td><code>Arcadia_SizeValue</code></td></tr>
  </table>
  <my-signature><code>
  void<br>
  Arcadia_safeMultiplyFull<my-mv>Suffix</my-mv><br>
  &nbsp;(<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv> multiplier,<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv> multiplicand,<br>
  &nbsp;&nbsp;<my-mv>HighType</my-mv>* productHigh,<br>
  &nbsp;&nbsp;<my-mv>LowType</my-mv>* productLow<br>
  &nbsp;)
  </code></my-signature>
  <p>The mathematical product is represented as two consecutive words, each the width of one operand. For <code>Integer8Value</code>, <code>Integer16Value</code>, <code>Integer32Value</code>, and <code>Integer64Value</code>, <my-mv>HighType</my-mv> is the corresponding signed <code>Arcadia_Integer*</code> type and <my-mv>LowType</my-mv> is the same-width unsigned <code>Arcadia_Natural*</code> type. The high word is the signed upper half of the two's-complement product; the low word holds its lower bits.</p>
  <p>For <code>Natural8Value</code>, <code>Natural16Value</code>, <code>Natural32Value</code>, <code>Natural64Value</code>, and <code>SizeValue</code>, both output words have the same type as the operands. <code>productHigh</code> and <code>productLow</code> are independently optional; if either is <code>NULL</code>, that word is not written. Neither pointer is required to be non-null. No thread parameter or overflow Boolean is used: a nonzero high word is part of the full product rather than an error.</p>

</section>
