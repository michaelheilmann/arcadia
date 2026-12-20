<h3 id="status-codes">Status codes</h3>
<p>Functions returning <code>Arcadia_ARMS_Status</code> report results explicitly, without jumps. Check the operation-specific contract rather than assuming every nonzero result leaves state unchanged.</p>
<table class="data-table">
  <thead><tr><th scope="col">Status suffix</th><th scope="col">Meaning</th></tr></thead>
  <tbody>
    <tr><td><code>Success</code></td><td>Operation completed.</td></tr>
    <tr><td><code>ArgumentValueInvalid</code></td><td>Invalid argument.</td></tr>
    <tr><td><code>AllocationFailed</code></td><td>Allocation failed.</td></tr>
    <tr><td><code>TypeExists</code></td><td>The type is already registered.</td></tr>
    <tr><td><code>TypeNotExists</code></td><td>The requested type is not registered.</td></tr>
    <tr><td><code>OperationInvalid</code></td><td>Operation not valid in the current state.</td></tr>
    <tr><td><code>EnvironmentFailed</code></td><td>Native environment failure.</td></tr>
    <tr><td><code>MutexAbandoned</code></td><td>Mutex ownership acquired on Windows after previous owner termination; protected data may be inconsistent.</td></tr>
  </tbody>
</table>
<h3 id="recursive-mutex">Recursive mutexes</h3>
<p><code>Arcadia_ARMS_Mutex</code> provides thread synchronization, unlike garbage-collector object locks, which retain managed objects. Initialize storage to zero before first use. Do not copy or move an initialized mutex. Initialization and destruction must be externally serialized; destruction requires no owners, waiters or concurrent calls. The mutex is independent of ARMS startup and shutdown.</p>
<p><code>Arcadia_ARMS_Mutex_initialize</code> creates an unlocked mutex. <code>Arcadia_ARMS_Mutex_lock</code> blocks until ownership is available; repeated calls by the owning thread increase its recursion depth. Each successful acquisition requires one unlock by that thread. The final unlock permits another thread to acquire ownership.</p>
<p>Initialization and acquisition are fallible operations. Release by the owner and destruction of an initialized, unlocked mutex with no concurrent users are <a href="#operation-contracts">conditionally infallible</a>. Callers satisfying those preconditions may rely on success. Unexpected native cleanup failures are invariant violations and terminate the process, including in release builds. Detectable null arguments and uninitialized state still return semantic diagnostics; destruction while owned or in use is prohibited and need not be detected.</p>
<p>On Windows, <code>MutexAbandoned</code> also grants ownership and requires an unlock; the caller must check or repair protected state before continuing. Other unsuccessful acquisitions do not grant ownership. POSIX does not promise recovery when a thread exits holding the mutex. Unlock by a non-owner is invalid. <code>Arcadia_ARMS_Mutex_uninitialize</code> releases the native resource and clears the storage on success. Null arguments return <code>ArgumentValueInvalid</code>; invalid initialization state returns <code>OperationInvalid</code>.</p>
<h4>Operation results</h4>
<table class="data-table">
  <thead><tr><th scope="col">Operation</th><th scope="col">Results under proper use</th></tr></thead>
  <tbody>
    <tr><td><code>Arcadia_ARMS_Mutex_initialize</code></td><td>Success, AllocationFailed, EnvironmentFailed. Failure leaves zero-initialized storage unchanged.</td></tr>
    <tr><td><code>Arcadia_ARMS_Mutex_lock</code></td><td>Success or MutexAbandoned grants ownership. OperationInvalid may indicate a recursion limit; EnvironmentFailed indicates another native acquisition error. Neither grants another acquisition.</td></tr>
    <tr><td><code>Arcadia_ARMS_Mutex_unlock</code></td><td>Success; releases one acquisition.</td></tr>
    <tr><td><code>Arcadia_ARMS_Mutex_uninitialize</code></td><td>Success; clears the storage, which may then be initialized again.</td></tr>
  </tbody>
</table>
<h4>Example</h4>
<pre><code>Arcadia_ARMS_Mutex mutex = { 0 };
Arcadia_ARMS_Status status = Arcadia_ARMS_Mutex_initialize(&amp;mutex);
if (status != Arcadia_ARMS_Status_Success) {
  return status;
}
status = Arcadia_ARMS_Mutex_lock(&amp;mutex);
if (status == Arcadia_ARMS_Status_Success) {
  /* Access protected state. */
  Arcadia_ARMS_Mutex_unlock(&amp;mutex);
} else if (status == Arcadia_ARMS_Status_MutexAbandoned) {
  /* Protected state may be inconsistent. Do not use it. */
  Arcadia_ARMS_Mutex_unlock(&amp;mutex);
}
/* No owner, waiters or concurrent users in this local example. */
Arcadia_ARMS_Mutex_uninitialize(&amp;mutex);
return status;</code></pre>
