<h3 id="operation-contracts">Operation contracts</h3>
<p>Arcadia ARMS uses explicit status values to describe operation results. Each operation has documented preconditions and a result contract. The caller is responsible for satisfying the preconditions.</p>
<dl class="definition-list">
  <dt>Fallible operation</dt>
  <dd>Even when its preconditions are satisfied, the operation may return a documented failure status. The caller must handle that result.</dd>
  <dt>Conditionally infallible operation</dt>
  <dd>If all documented preconditions are satisfied, the operation shall succeed. A caller that has established these preconditions may rely on success without a separate recovery path.</dd>
  <dt>Invariant violation</dt>
  <dd>An unexpected implementation failure of a conditionally infallible operation is not a recoverable operation result. Native results must be checked; the implementation must not silently continue as if cleanup succeeded. Mutex cleanup calls a non-returning internal failure handler on such unexpected native failures in both debug and release builds. The handler terminates the process; it is not an optimizer assumption or a debug-only assertion.</dd>
</dl>
<p>Explicit argument or state diagnostics do not weaken a conditional guarantee. They diagnose detectable precondition violations; not every violation can be detected. In particular, callers must establish exclusive access before destroying synchronization resources.</p>
