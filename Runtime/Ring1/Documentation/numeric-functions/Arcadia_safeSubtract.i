<section class="cxx entity procedure">
  <h1 id="Arcadia_safeSubtract%2a">Arcadia_safeSubtract*</h1>
  <my-signature><code>
  Arcadia_BooleanValue<br>
  Arcadia_safeSubtract<my-mv>Suffix</my-mv><br>
  &nbsp;(<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv> a,<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv> b,<br>
  &nbsp;&nbsp;<my-mv>Type</my-mv>* result<br>
  &nbsp;)
  </code></my-signature>
  <my-summary>Compute a checked fixed-width subtraction.</my-summary>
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
  <p>Calculate <code>a - b</code>. Return <code>Arcadia_BooleanValue_True</code> and write the result through <code>result</code> when it is representable in <my-mv>Type</my-mv>. If it overflows or underflows, return <code>Arcadia_BooleanValue_False</code> without modifying <code>*result</code>.</p>
  <p><code>a</code> and <code>b</code> are input values. <code>result</code> must point to a valid, writable <my-mv>Type</my-mv> object; passing <code>NULL</code> violates the precondition. These functions do not take a thread parameter and do not signal overflow through the thread status.</p>
</section>
