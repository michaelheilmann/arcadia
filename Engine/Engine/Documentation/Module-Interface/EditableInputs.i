<section class="cxx entity">
<h1 id="Arcadia_Engine_UI_TextInputNode">Arcadia_Engine_UI_TextInputNode</h1>
<p>Include <code>Arcadia/Engine/UI/Include.h</code>. A single-line editable widget
deriving from <code>WidgetNode</code>. The ADL types <code>UI.TextInput</code>
and <code>UI.NumericInput</code> instantiate the same runtime node, with a
numeric editing state in the latter case. See the
<a href="<@ emit(siteAddress); @>/Arcadia/ADL/Specification/#ui-text-input">ADL input definitions</a>
for literal properties and validation.</p>
<p>The node implements Focusable, HitTestable, KeyboardInput, TextInput,
PointerInput and Renderable. Committed UTF-8 text is delivered through TextInput;
physical key events provide navigation and editing commands, not character
translation. Only the focused, enabled node receives edits. Read-only nodes
allow navigation and selection and consume text without inserting it. Focus
loss preserves the draft. NUL, CR, LF, NEL, line separator and paragraph separator
are prohibited. Cursor and selection indices are Unicode codepoint boundaries,
not byte offsets or grapheme-cluster boundaries.</p>
<figure>
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 640 168" width="640" style="max-width:100%;height:auto" role="img" aria-labelledby="input-scroll-title input-scroll-desc">
<title id="input-scroll-title">Single-line selection and horizontal scrolling</title>
<desc id="input-scroll-desc">A long field is clipped to its rectangle. Moving the caret from the beginning to the end scrolls the text. A blue rectangle marks the selected range.</desc>
<defs><clipPath id="input-scroll-a"><rect x="22" y="34" width="282" height="40"/></clipPath><clipPath id="input-scroll-b"><rect x="336" y="34" width="282" height="40"/></clipPath></defs>
<rect x="0" y="0" width="640" height="168" rx="8" fill="#f3f5f8"/>
<g font-family="sans-serif" fill="#182433" font-size="15"><text x="20" y="24">Caret at start</text><text x="334" y="24">Caret at end</text></g>
<rect x="18" y="30" width="290" height="48" rx="4" fill="#242a32" stroke="#64748b"/><rect x="332" y="30" width="290" height="48" rx="4" fill="#242a32" stroke="#64748b"/>
<g font-family="monospace" font-size="19" fill="#fff">
<g clip-path="url(#input-scroll-a)"><text x="24" y="60">Arcadia editable text field example</text><path d="M24 39V69" stroke="#fff" stroke-width="2"/></g>
<g clip-path="url(#input-scroll-b)"><rect x="516" y="39" width="100" height="30" fill="#365b9e"/><text x="230" y="60">Arcadia editable text field example</text><path d="M617 39V69" stroke="#fff" stroke-width="2"/></g>
</g>
<g fill="#182433" font-family="sans-serif" font-size="14"><text x="20" y="102">Left / Home</text><text x="334" y="102">Right / End</text><text x="20" y="140">The field clips its contents and adjusts the horizontal offset to expose the caret.</text></g>
</svg>
<figcaption>Selection, caret and clipped text are rendered separately. The horizontal offset also participates in pointer hit positioning. No scrollbar is required.</figcaption>
</figure>
<table><thead><tr><th>Operation</th><th>Behavior</th></tr></thead><tbody>
<tr><td>Click, drag, Shift-click</td><td>Place or extend selection.</td></tr>
<tr><td>Left, Right, Home, End with optional Shift</td><td>Move caret or extend selection.</td></tr>
<tr><td>Backspace, Delete</td><td>Remove selection or adjacent codepoint.</td></tr>
<tr><td>Return / Escape</td><td>Commit / restore committed content.</td></tr>
<tr><td>Up / Down (numeric mode with step)</td><td>Attempt an increase / decrease from the committed value.</td></tr>
</tbody></table>
<pre><code>Arcadia_Engine_UI_TextInputNode* Arcadia_Engine_UI_TextInputNode_create(Arcadia_Thread* thread);
Arcadia_Engine_UI_TextInputNode* Arcadia_Engine_UI_TextInputNode_createFromDefinition(
    Arcadia_Thread* thread, Arcadia_Engine_Visuals_BackendContext* backend,
    Arcadia_ADL_UI_TextInputDefinition* source);
Arcadia_Engine_UI_TextInputNode* Arcadia_Engine_UI_TextInputNode_createFromNumericDefinition(
    Arcadia_Thread* thread, Arcadia_Engine_Visuals_BackendContext* backend,
    Arcadia_ADL_UI_NumericInputDefinition* source);
Arcadia_Engine_UI_TextEditState* Arcadia_Engine_UI_TextInputNode_getEditor(
    Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self);
Arcadia_BooleanValue Arcadia_Engine_UI_TextInputNode_insertText(
    Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self, Arcadia_String* text);
void Arcadia_Engine_UI_TextInputNode_setEnabled(
    Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self, Arcadia_BooleanValue enabled);
void Arcadia_Engine_UI_TextInputNode_setReadOnly(
    Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self, Arcadia_BooleanValue readOnly);</code></pre>
<p>Root the receiver and managed arguments during calls. The returned editor is
borrowed; direct editing-state operations bypass widget notifications. Use the
node's event path for user edits. Disabling a node clears its focus and drag state.
The node can be created without a graphics backend for state-only tests.
Clipboard commands, grapheme-aware editing and IME preedit rendering are not
provided by this widget.</p>
</section>
<section class="cxx entity">
<h1 id="Arcadia_Engine_UI_TextEditState">Arcadia_Engine_UI_TextEditState</h1>
<p>Backend-independent draft, committed text, anchor and caret. New states are
empty. <code>getText</code> returns an immutable snapshot, <code>getCommittedText</code>
returns the accepted string. Keep both rooted when retaining them independently
of the state. Do not mutate the owned StringBuilder directly.</p>
<table><thead><tr><th>Method (prefix Arcadia_Engine_UI_TextEditState_)</th><th>Contract</th></tr></thead><tbody>
<tr><td>create, getText, getCommittedText</td><td>Create and inspect state.</td></tr>
<tr><td>getCaret, getAnchor, setSelection</td><td>Zero-based codepoint positions; both endpoints must lie in the closed interval from zero to draft length.</td></tr>
<tr><td>setText</td><td>Replace draft and committed text; collapse selection at end.</td></tr>
<tr><td>insertText, backspace, deleteForward</td><td>Replace or remove the selected range, or edit at the caret. Boolean result reports content changes, not selection changes.</td></tr>
<tr><td>moveLeft, moveRight, moveHome, moveEnd</td><td>Move or extend selection according to the extend flag.</td></tr>
<tr><td>isDirty, commit, cancel</td><td>Compare draft with accepted text; commit preserves selection, cancel restores committed text and collapses selection at end.</td></tr>
</tbody></table>
</section>
<section class="cxx entity">
<h1 id="Arcadia_Engine_UI_NumericEditState">Arcadia_Engine_UI_NumericEditState</h1>
<p>Owns a TextEditState and an accepted Integer64 or finite Real64
<code>Arcadia_Value</code>. Initial value is Integer64 zero. Bounds are inclusive
and either Void or the same numeric type. Clear incompatible bounds and precision
before changing type. The borrowed editor is for draft manipulation only:
do not directly set its committed text, commit or cancel it.</p>
<table><thead><tr><th>Method (prefix Arcadia_Engine_UI_NumericEditState_)</th><th>Contract</th></tr></thead><tbody>
<tr><td>create, getEditor, getValue</td><td>Create state, borrow editor, read committed typed value.</td></tr>
<tr><td>setValue, setBounds</td><td>Validate type, finiteness and bounds. Invalid arguments raise ArgumentValueInvalid. Setting a value normalizes both draft and committed representation.</td></tr>
<tr><td>setPrecision</td><td>Void or Natural32 for Real64. Expand the shortest round-trip representation to fixed point and pad fractional digits without rounding. Replaces draft with formatted committed value.</td></tr>
<tr><td>commit</td><td>Parse locale-independent decimal draft, reject malformed, overflowing, nonfinite or out-of-bounds values; accepted commits normalize the representation.</td></tr>
<tr><td>cancel</td><td>Restore formatted accepted value.</td></tr>
<tr><td>step</td><td>Apply a positive same-type increment to the committed value. Real64 steps add or subtract the shortest round-trip decimal operands exactly using Ring1 BigReal, then convert once to Real64; display precision does not quantize the result. Reject overflow or exceeded bounds without clamping; changed steps replace the draft, unchanged steps preserve it.</td></tr>
</tbody></table>
<p><code>Arcadia_Engine_UI_NumericEditStateResult</code> distinguishes
<code>Rejected</code>, <code>Unchanged</code> and <code>Changed</code>.
Rejected operations preserve both draft and accepted value. Precision does not
restrict accepted typed digits; very large precision settings require memory
proportional to the requested length.</p>
<figure>
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 640 184" width="640" style="max-width:100%;height:auto" role="img" aria-labelledby="numeric-state-title">
<title id="numeric-state-title">Numeric commit and rejection with bounds zero to one</title>
<rect width="640" height="184" rx="8" fill="#f3f5f8"/>
<g font-family="sans-serif" fill="#182433" font-size="15"><text x="20" y="26">Draft</text><text x="250" y="26">Return</text><text x="434" y="26">Accepted Real64</text></g>
<g fill="#242a32"><rect x="20" y="38" width="176" height="44" rx="4"/><rect x="20" y="108" width="176" height="44" rx="4"/><rect x="434" y="38" width="176" height="44" rx="4"/><rect x="434" y="108" width="176" height="44" rx="4"/></g>
<g font-family="monospace" font-size="21" fill="white"><text x="30" y="67">0.625</text><text x="30" y="137">1.2</text><text x="444" y="67">0.625</text><text x="444" y="137">0.625</text></g>
<g font-family="sans-serif" font-size="14" fill="#182433"><text x="244" y="58">Accepted</text><text x="244" y="128">Rejected: bounds</text></g>
<path d="M200 71H424l-8-5m8 5-8 5M200 141H424l-8-5m8 5-8 5" fill="none" stroke="#475569" stroke-width="2"/>
<text x="20" y="173" font-family="sans-serif" font-size="13" fill="#182433">Escape restores the accepted representation; rejection never changes the accepted number.</text>
</svg>
<figcaption>Draft and accepted numeric state are distinct. Precision 2 preserves the additional digit in 0.625.</figcaption>
</figure>
</section>
<section class="cxx entity">
<h1 id="editable-input-notifications">Editable input notifications</h1>
<p>Each signal getter below returns a borrowed signal. Callbacks receive the
receiver and sender (two arguments, no additional payload); read the current
state from the sender. State is updated before emission. Callbacks may reenter
the control; they must leave the caller-owned signal frame untouched.</p>
<table><thead><tr><th>Getter (prefix Arcadia_Engine_UI_TextInputNode_)</th><th>When emitted</th></tr></thead><tbody>
<tr><td>getChangedSignal</td><td>Actual draft mutation, including normalization or restoration.</td></tr>
<tr><td>getCommittedSignal</td><td>Successful explicit commit, even unchanged, or a changed step.</td></tr>
<tr><td>getCancelledSignal</td><td>Explicit cancellation, even when clean.</td></tr>
<tr><td>getValueChangedSignal</td><td>Accepted typed numeric value changes.</td></tr>
</tbody></table>
<p>Rejected numeric commits and unsuccessful steps emit no success
notifications. Numeric normalization emits changed only when the displayed
draft changes; accepted numeric changes then emit valueChanged, and explicit
commits emit committed. Programmatic numeric assignment emits no committed
signal. Equality is numeric equality (signed zero compares equal).</p>
<pre><code>Arcadia_Value Arcadia_Engine_UI_TextInputNode_getNumericValue(
    Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self);
void Arcadia_Engine_UI_TextInputNode_setNumericValue(
    Arcadia_Thread* thread, Arcadia_Engine_UI_TextInputNode* self, Arcadia_Value value);</code></pre>
<p>These methods require numeric mode. Assignment preserves the selected type
and bounds; an equal value is a no-op that preserves any dirty draft.</p>
</section>
<section class="cxx entity">
<h1 id="editable-input-slider">Slider synchronization</h1>
<p>Connect the slider's changed signal to the numeric input's typed setter and
the input's valueChanged signal to the slider's setter. Use matching bounds
and a continuous slider (step zero) if arbitrary accepted typed values must
remain exact. A quantizing slider requires a deliberate application policy.
The Controls example uses an exception-safe recursion guard and equal-value
suppression. Do not connect draft changes to the slider.</p>
<figure>
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 640 174" width="640" style="max-width:100%;height:auto" role="img" aria-labelledby="sync-title">
<title id="sync-title">Bidirectional slider synchronization on accepted values</title>
<rect width="640" height="174" rx="8" fill="#f3f5f8"/>
<g font-family="sans-serif" font-size="14" fill="#182433"><text x="22" y="24">Slider</text><text x="428" y="24">Numeric input</text><text x="263" y="57">changed</text><text x="245" y="122">valueChanged</text></g>
<path d="M28 80H202" stroke="#64748b" stroke-width="5" stroke-linecap="round"/><circle cx="137" cy="80" r="10" fill="#365b9e"/>
<rect x="428" y="57" width="190" height="46" rx="4" fill="#242a32"/><text x="440" y="87" font-family="monospace" font-size="22" fill="white">0.625</text>
<path d="M210 68H417l-8-5m8 5-8 5M417 98H210l8-5m-8 5 8 5" stroke="#475569" fill="none" stroke-width="2"/>
<text x="22" y="154" font-family="sans-serif" font-size="14" fill="#182433">Equal-value suppression + recursion guard; uncommitted drafts never move the slider.</text>
</svg>
<figcaption>Both controls share the accepted numeric value rather than the transient draft.</figcaption>
</figure>
</section>
