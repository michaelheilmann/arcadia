<section class="cxx entity class">
<h1 id="Arcadia_ADL_UI_TextInputDefinition">Arcadia_ADL_UI_TextInputDefinition</h1>
<my-signature><code>Arcadia_ADL_UI_TextInputDefinition</code></my-signature>
<my-summary>The definition of a single-line text input widget.</my-summary>
<my-remarks>
<p>The definition stores the rectangle, initial text and enabled/read-only flags. The asset type is <code>UI.TextInput</code>. See <a href="<@ emit(siteAddress); @>/Arcadia/ADL/Specification/#ui-text-input">the specification</a> for validation and editing semantics.</p>
<figure><img src="../Specification/images/text-input.svg" alt="Text selection and horizontal scrolling" width="720" style="max-width: 100%; height: auto"><figcaption>Text input selection and caret.</figcaption></figure>
</my-remarks>
<section class="cxx methods"><h1>Methods</h1>
<section class="cxx method"><h1 id="Arcadia_ADL_UI_TextInputDefinition_create">Arcadia_ADL_UI_TextInputDefinition_create</h1>
<my-signature><code>
Arcadia_ADL_UI_TextInputDefinition* Arcadia_ADL_UI_TextInputDefinition_create
&nbsp;&nbsp;(Arcadia_Thread* thread, Arcadia_ADL_Definitions* definitions, Arcadia_String* name,
&nbsp;&nbsp;Arcadia_Integer32Value left, Arcadia_Integer32Value bottom,
&nbsp;&nbsp;Arcadia_Natural32Value width, Arcadia_Natural32Value height,
&nbsp;&nbsp;Arcadia_String* text, Arcadia_BooleanValue enabled, Arcadia_BooleanValue readOnly)
</code></my-signature>
<my-summary>Create a definition from the supplied initial text, rectangle and flags. The caller supplies values conforming to the asset contract.</my-summary>
</section></section></section>

<section class="cxx entity class">
<h1 id="Arcadia_ADL_UI_NumericInputDefinition">Arcadia_ADL_UI_NumericInputDefinition</h1>
<my-signature><code>Arcadia_ADL_UI_NumericInputDefinition</code></my-signature>
<my-summary>The definition of a signed integer or real number input widget.</my-summary>
<my-remarks>
<p>The tag of <code>value</code> selects Integer64 or Real64. Optional <code>minimum</code>, <code>maximum</code> and <code>step</code> are Void or values of that same type. Optional <code>precision</code> is Void or Natural32 and applies only to Real64. The asset type is <code>UI.NumericInput</code>. See <a href="<@ emit(siteAddress); @>/Arcadia/ADL/Specification/#ui-numeric-input">the specification</a> for constraints.</p>
<figure><img src="../Specification/images/numeric-input.svg" alt="Accepted and rejected numeric drafts" width="720" style="max-width: 100%; height: auto"><figcaption>A rejected edit preserves the committed value.</figcaption></figure>
</my-remarks>
<section class="cxx methods"><h1>Methods</h1>
<section class="cxx method"><h1 id="Arcadia_ADL_UI_NumericInputDefinition_create">Arcadia_ADL_UI_NumericInputDefinition_create</h1>
<my-signature><code>
Arcadia_ADL_UI_NumericInputDefinition* Arcadia_ADL_UI_NumericInputDefinition_create
&nbsp;&nbsp;(Arcadia_Thread* thread, Arcadia_ADL_Definitions* definitions, Arcadia_String* name,
&nbsp;&nbsp;Arcadia_Integer32Value left, Arcadia_Integer32Value bottom,
&nbsp;&nbsp;Arcadia_Natural32Value width, Arcadia_Natural32Value height,
&nbsp;&nbsp;Arcadia_Value value, Arcadia_Value minimum, Arcadia_Value maximum,
&nbsp;&nbsp;Arcadia_Value step, Arcadia_Value precision,
&nbsp;&nbsp;Arcadia_BooleanValue enabled, Arcadia_BooleanValue readOnly)
</code></my-signature>
<my-summary>Create a definition from typed numeric values and flags. The caller supplies values conforming to the asset contract.</my-summary>
</section></section></section>
