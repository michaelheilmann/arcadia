  <h3>Managed objects and reachability</h3>
  <p>
  Arcadia ARMS allows for the creation of objects and maintains a set of these created objects called the <em>universe</em> \(U\).
  When an object \(x\) is created, a type \(a\) is associated with that object.
  That type \(a\) provides means to Arcadia ARMS to determine the objects reachable from that object \(x\) and to properly destroy the object \(x\).
  To determine which objects are to be retained and are to be destroyed, Arcadia ARMS starts from a subset of the universe called the <em>root set</em> \(R \subseteq U\) and visits all objects transitively reachable from \(R\).
  The reachable objects are called <em>live objects</em> \(L \subseteq U\).
  All other objects are called <em>dead objects</em> \(D\). \(L\) and \(D\) are disjoint and partition the universe such that \(U = L \cup D\)
  (also note that \(R \subseteq L\) and \(R \cap D = \emptyset\)).
  Arcadia ARMS removes all dead objects \(D\) from the universe \(U\) such that \(U@@new = U@@old - D\) and destroys them.
  </p>
<h3>Synchronization and ownership</h3>
<p>A recursive mutex grants exclusive ownership to one thread at a time. The owner can acquire it repeatedly and must release each acquisition. Other threads cannot enter until the final release. This is separate from the collector's object locks, which retain managed objects as roots and do not provide mutual exclusion. The existence of a mutex interface does not make the collector's global state thread-safe; callers must serialize access to that state.</p>
