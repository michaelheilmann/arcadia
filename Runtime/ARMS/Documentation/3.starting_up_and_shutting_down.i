<h3 id="startup-shutdown">Starting up and shutting down</h3>
<p><code>Arcadia_ARMS_startup(void)</code> is fallible. Each successful call acquires one collector handle. Allocation or environment failures and reference-count overflow may prevent acquisition.</p>
<p><code>Arcadia_ARMS_shutdown(void)</code> relinquishes one handle. It is conditionally infallible when a handle is held and, on final shutdown, no managed objects or collector locks remain. A call without a handle returns <code>Arcadia_ARMS_Status_OperationInvalid</code>. Remaining objects or locks at final shutdown constitute a fatal invariant violation.</p>
<p>Except for independent primitives such as mutexes, collector services require a held handle. Serialize access to the collector and its startup and shutdown.</p>
