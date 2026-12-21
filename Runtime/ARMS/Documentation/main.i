<main>
<div class="left-column"></div>
<div class="center-column">
  <h1>Michael Heilmann's Arcadia Automatic Resource Management System (Arcadia ARMS)</h1>
  <p>
  This is the documentation for Michael Heilmann's Arcadia Automatic Resource Management System (Arcadia ARMS),
  henceforth Arcadia ARMS. Arcadia ARMS provides precise stop-the-world garbage collection, unmanaged memory management and native synchronization primitives for programs written in C. Arcadia ARMS is available at <a href="<@ emit(siteAddress); @>/Arcadia/ARMS">michaelheilmann.com/Arcadia/ARMS</a>.
  </p>

  <h2>Introduction</h2>
  <p>Include <code>Arcadia/ARMS/Include.h</code> and check the explicit status returns of fallible operations. The mutex interface does not require garbage collector startup. The following example acquires and releases a collector handle.</p>
  <pre><code>Arcadia_ARMS_Status status = Arcadia_ARMS_startup();
if (status != Arcadia_ARMS_Status_Success) {
  return status;
}
/* Use the collector; release all managed resources before final shutdown. */
return Arcadia_ARMS_shutdown();</code></pre>
  <@ include("1.files.i"); @>
  <h2>Concepts and Terms</h2>
  <@ include("2.how_arms_works.i"); @>
  <@ include("7.operation-contracts.i"); @>
  <h2>Module Interface</h2>
  <@ include("6.status-and-mutex.i"); @>
  <@ include("3.starting_up_and_shutting_down.i"); @>
  <@ include("4.managed-memory.i"); @>
  <@ include("5.unmanaged-memory.i"); @>
</div>
<div class="right-column"></div>
</main>
