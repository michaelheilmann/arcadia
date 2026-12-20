<section class="cxx entity procedure">
  <h1 id="Arcadia_safeAdd%2a">Arcadia_safeAdd*</h1>
  <my-signature><code>
  Arcadia_BooleanValue<br>
  Arcadia_safeAdd<my-mv>Suffix</my-mv><br>
  &nbsp;(<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv> a,<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv> b,<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv>* result<br>
  &nbsp;)
  </code></my-signature>
  <my-summary>Compute a checked fixed-width addition.</my-summary>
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
  <p>Calculate <code>a + b</code>. Return <code>Arcadia_BooleanValue_True</code> and write the result through <code>result</code> when it is representable in <my-mv>Type</my-mv>. If it overflows, return <code>Arcadia_BooleanValue_False</code> without modifying <code>*result</code>.</p>
  <p><code>a</code> and <code>b</code> are input values. <code>result</code> must point to a valid, writable <my-mv>Type</my-mv> object; passing <code>NULL</code> violates the precondition. These functions do not take a thread parameter and do not signal overflow through the thread status.</p>
</section>

<section class="cxx entity procedure">
  <h1 id="Arcadia_safeAddFull%2a">Arcadia_safeAddFull*</h1>
  <my-summary>Compute the full-width sum, preserving its high and low words.</my-summary>
  <p>These functions are distinct from checked addition: the two output words are written even when the sum does not fit in the original width. They return <code>void</code>.</p>
  <h2>Signed integer addition</h2>
  <my-signature><code>
  void<br>
  Arcadia_safeAddFull<my-mv>Suffix</my-mv><br>
  &nbsp;(<br>
  &nbsp;&nbsp;<my-mv>SignedType</my-mv> a,<br>
  &nbsp;&nbsp;<my-mv>SignedType</my-mv> b,<br>
  &nbsp;&nbsp;<my-mv>SignedType</my-mv>* hi,<br>
  &nbsp;&nbsp;<my-mv>UnsignedType</my-mv>* lo<br>
  &nbsp;)
  </code></my-signature>
  <p>Supported suffixes: <code>Integer8Value</code>, <code>Integer16Value</code>, <code>Integer32Value</code>, <code>Integer64Value</code>. <my-mv>SignedType</my-mv> is the corresponding <code>Arcadia_Integer*</code> or standard signed integer type, and <my-mv>UnsignedType</my-mv> is its same-width unsigned counterpart. <code>*hi</code> holds the signed high word and <code>*lo</code> the unsigned low word, forming the two's-complement extended sum. Both output pointers must be non-null.</p>
  <h2>Unsigned natural and size addition</h2>
  <my-signature><code>
  void<br>
  Arcadia_safeAddFull<my-mv>Suffix</my-mv><br>
  &nbsp;(<br>
  &nbsp;&nbsp;Arcadia_Thread* thread,<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv> augend,<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv> addend,<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv>* sumHigh,<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv>* sumLow<br>
  &nbsp;)
  </code></my-signature>
  <table>
    <tr><th>Suffix</th><th>Type</th></tr>
    <tr><td><code>Natural8Value</code></td><td><code>Arcadia_Natural8Value</code></td></tr>
    <tr><td><code>Natural16Value</code></td><td><code>Arcadia_Natural16Value</code></td></tr>
    <tr><td><code>Natural32Value</code></td><td><code>Arcadia_Natural32Value</code></td></tr>
    <tr><td><code>Natural64Value</code></td><td><code>Arcadia_Natural64Value</code></td></tr>
    <tr><td><code>SizeValue</code></td><td><code>Arcadia_SizeValue</code></td></tr>
  </table>
  <p><code>sumHigh</code> receives the carry word (zero or one); <code>sumLow</code> receives the low word. <code>thread</code>, <code>sumHigh</code>, and <code>sumLow</code> must be valid non-null pointers. A null output is reported through <code>thread</code> using <code>Arcadia_Status_ArgumentValueInvalid</code> and a jump. Unlike the checked functions, this family has a thread parameter.</p>

</section>
