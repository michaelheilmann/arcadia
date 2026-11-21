      <h2 id="user-interface">6 User interface definitions</h2>
      <p>
      The user-interface definitions describe widgets and the panels that contain
      them. The widget definitions share a rectangle, described by the entries
      <code>left</code> and <code>bottom</code>, the coordinates of the lower-left
      corner in canvas coordinates, and by the entries <code>width</code> and
      <code>height</code>. Each registered user-interface type is validated
      against its own schema before construction.
      </p>
      <p>
      The alignment entries <code>horizontalAlignment</code>,
      <code>verticalAlignment</code>, <code>mainAlignment</code>, and
      <code>crossAlignment</code> are ordinary strings. The current implementation
      stores the value as written for the legacy definitions. The new
      <code>UI.Panel</code> definition validates its layout alignment values.
      </p>

      <h3>UI.Button</h3>
      <p>Type name: <code>"UI.Button"</code>. A rectangular user-interface button.</p>
      <pre>
"type"                     : "UI.Button"
"name"                     : &lt;string&gt;
"left"                     : &lt;number&gt;   // Integer32
"bottom"                   : &lt;number&gt;   // Integer32
"width"                    : &lt;number&gt;   // Natural32
"height"                   : &lt;number&gt;   // Natural32
"text"                     : &lt;string&gt;   // the button label
"horizontalAlignment"      : &lt;string&gt;   // optional, defaults to "Center"
"verticalAlignment"        : &lt;string&gt;   // optional, defaults to "Center"
"backgroundColor"          : &lt;string or map&gt; // required, named reference or inline Color
"hoveredBackgroundColor"   : &lt;string or map&gt; // optional, named reference or inline Color
"pressedBackgroundColor"   : &lt;string or map&gt; // optional, named reference or inline Color
"disabledBackgroundColor"  : &lt;string or map&gt; // optional, named reference or inline Color
"focusedBackgroundColor"   : &lt;string or map&gt; // optional, named reference or inline Color
"pixelSize"                : &lt;number&gt;   // optional, Natural32, defaults to 24
"borderWidth"              : &lt;number&gt;   // optional, Natural32, defaults to 0
"borderRed"                : &lt;number&gt;   // optional, Natural8, defaults to 87
"borderGreen"              : &lt;number&gt;   // optional, Natural8, defaults to 104
"borderBlue"               : &lt;number&gt;   // optional, Natural8, defaults to 118
      </pre>
      <p>
      The <code>text</code> entry is the label associated with the button. An omitted
      alignment entry becomes <code>"Center"</code>. The <code>backgroundColor</code>
      entry is required. Omitting it is a semantical error during reading; no
      default Color is created. Each of the five color entries accepts either
      a String reference to a named <code>"Color"</code> or an inline
      <code>"Color"</code> map without <code>name</code>, as specified in
      section 3. String references resolve and type-check during linking.
      </p>
      <p>
      The four state color entries are optional. An omitted
      <code>hoveredBackgroundColor</code>, <code>pressedBackgroundColor</code>,
      <code>disabledBackgroundColor</code>, or <code>focusedBackgroundColor</code>
      uses the same logical ADL Color definition as <code>backgroundColor</code>,
      whether named or inline; no additional definition occurrence is created.
      Consumers may still copy or convert its component values. Separately written
      inline Colors, even with identical values, denote distinct occurrences.
      Inline Colors contain no references of their own and therefore need no
      further reference resolution.
      </p>
      <p>Valid example (one complete ADL asset):</p>
      <pre>
{
  type: "UI.Button", name: "Buttons.Start",
  left: 0, bottom: 0, width: 100, height: 32, text: "Start",
  backgroundColor: { type: "Color", red: 255, green: 0, blue: 0 },
  hoveredBackgroundColor: { type: "Color", red: 200, green: 0, blue: 0 }
}
      </pre>
      <p>
      Each inline Color in this example is a distinct occurrence. The String
      reference form, such as <code>backgroundColor: "Colors.Red"</code>, also
      remains valid when <code>Colors.Red</code> is a separately loaded named
      Color. A map with a missing <code>type</code>, a nested <code>name</code>,
      missing RGB components, or a non-Color type is invalid.
      </p>
      <p>
      The former <code>backgroundRed</code>, <code>backgroundGreen</code>, and
      <code>backgroundBlue</code> entries are no longer permitted in a
      <code>UI.Button</code> definition. An occurrence of any of these entries
      is a semantical error during reading, even if <code>backgroundColor</code>
      is also present. This is a deliberate backward-incompatible change;
      existing assets using these entries must be migrated.
      </p>
      <p>
      <code>pixelSize</code> is the text size in pixels,
      <code>borderWidth</code> the border thickness in pixels, and
      <code>borderRed</code>, <code>borderGreen</code>, <code>borderBlue</code> the
      border color as 8-bit RGB components.
      </p>

      <h3>UI.Label</h3>
      <p>Type name: <code>"UI.Label"</code>. A user-interface text label.</p>
      <pre>
"type"                : "UI.Label"
"name"                : &lt;string&gt;
"left"                : &lt;number&gt;   // Integer32
"bottom"              : &lt;number&gt;   // Integer32
"width"               : &lt;number&gt;   // Natural32
"height"              : &lt;number&gt;   // Natural32
"text"                : &lt;string&gt;   // the label text
"horizontalAlignment" : &lt;string&gt;
"verticalAlignment"   : &lt;string&gt;
"red"                 : &lt;number&gt;   // Natural8, the red component
"green"               : &lt;number&gt;   // Natural8, the green component
"blue"                : &lt;number&gt;   // Natural8, the blue component
"alpha"               : &lt;number&gt;   // Natural8, the alpha component
"pixelSize"           : &lt;number&gt;   // Natural32
      </pre>
      <p>
      The <code>red</code>, <code>green</code>, <code>blue</code>, and
      <code>alpha</code> entries describe the text color as 8-bit components.
      Unlike <code>"UI.Button"</code>, no entry of this definition is optional.
      </p>

      <h3 id="ui-text-input">UI.TextInput</h3>
      <p>Type name: <code>"UI.TextInput"</code>. A single-line editable text field.</p>
      <pre>
"type"     : "UI.TextInput"
"name"     : &lt;string&gt;
"left"     : &lt;number&gt; // Integer32
"bottom"   : &lt;number&gt; // Integer32
"width"    : &lt;number&gt; // Natural32
"height"   : &lt;number&gt; // Natural32
"text"     : &lt;string&gt; // optional, default ""
"enabled"  : &lt;string&gt; // Boolean, optional, default "true"
"readOnly" : &lt;string&gt; // Boolean, optional, default "false"
      </pre>
      <p>
      The text entry initializes both the displayed draft and the committed text.
      Text must not contain U+0000, U+000A, U+000D, U+0085, U+2028 or U+2029.
      A selection consists of two Unicode code-point boundaries, the anchor and
      the caret. Inserting text replaces the selected range. A collapsed selection
      denotes an insertion position. Navigation and deletion do not split UTF-8
      sequences. The field clips its contents to its interior and scrolls
      horizontally to keep the caret visible.
      </p>
      <p>
      A disabled field does not accept user input. An enabled read-only field
      permits focus, caret movement and selection but not user modification.
      Return commits the draft; Escape restores the committed text.
      Losing focus preserves the draft without committing it. Programmatic
      initialization is independent of the user-input restrictions.
      </p>
      <figure>
        <img src="images/text-input.svg" alt="Text input with selected text, caret, and a horizontally scrolled long value" width="720" style="max-width: 100%; height: auto">
        <figcaption>The selection extends between the anchor and caret. Scrolling changes the visible portion, not the underlying text.</figcaption>
      </figure>
      <p>Valid example:</p>
      <pre>
{
  type: "UI.TextInput", name: "Fields.Title",
  left: 0, bottom: 0, width: 240, height: 32,
  text: "Arcadia"
}
      </pre>

      <h3 id="ui-numeric-input">UI.NumericInput</h3>
      <p>Type name: <code>"UI.NumericInput"</code>. An editable field for a signed integer or a real number.</p>
      <pre>
"type"       : "UI.NumericInput"
"name"       : &lt;string&gt;
"left"       : &lt;number&gt; // Integer32
"bottom"     : &lt;number&gt; // Integer32
"width"      : &lt;number&gt; // Natural32
"height"     : &lt;number&gt; // Natural32
"numberType" : "Integer64" | "Real64"
"value"      : &lt;number&gt;
"minimum"    : &lt;number&gt; // optional, inclusive
"maximum"    : &lt;number&gt; // optional, inclusive
"step"       : &lt;number&gt; // optional, positive
"precision"  : &lt;number&gt; // optional, Natural32, Real64 only
"enabled"    : &lt;string&gt; // Boolean, optional, default "true"
"readOnly"   : &lt;string&gt; // Boolean, optional, default "false"
      </pre>
      <p>
      Value, bounds and step must be representable in the selected number type.
      Integer64 entries denote signed 64-bit integers; Real64 entries denote
      finite 64-bit floating-point values. The minimum must not exceed the
      maximum, and the initial value must satisfy each supplied bound.
      Omitted bounds impose no additional restriction on the representable
      domain. A supplied step must be strictly positive; it defines the
      increment for explicit stepping, not a restriction on typed values.
      Without a step, explicit stepping is unavailable.
      </p>
      <p>
      The field uses the text input editing and focus rules. Integer text accepts
      an optional sign followed by decimal digits. Real text accepts an optional
      sign, decimal digits with an optional decimal point and an optional
      decimal exponent introduced by e or E. At least one significand digit is
      required, and an exponent must contain digits. Parsing is locale independent.
      An incomplete draft is permitted during editing. Commit rejects malformed
      text, overflow, non-finite results and out-of-range values without changing
      the last committed number. Escape restores its formatted representation.
      Successful commit formats the accepted value in a locale-independent form
      that round-trips to the same number. An optional precision specifies the
      minimum number of fractional decimal digits in fixed-point representations;
      additional digits are retained when required for round-trip accuracy.
      Precision does not quantize the committed number.
      </p>
      <figure>
        <img src="images/numeric-input.svg" alt="Numeric input showing a valid signed real draft and a rejected out-of-range draft with the committed value preserved" width="720" style="max-width: 100%; height: auto">
        <figcaption>Editing the draft and accepting a typed number are distinct operations. A rejected commit preserves the last accepted number.</figcaption>
      </figure>
      <p>Valid examples (separate named assets):</p>
      <pre>
{
  type: "UI.NumericInput", name: "Fields.Segments",
  left: 0, bottom: 0, width: 160, height: 32,
  numberType: "Integer64", value: 16, minimum: 3, maximum: 128, step: 1
}
{
  type: "UI.NumericInput", name: "Fields.CameraX",
  left: 0, bottom: 40, width: 160, height: 32,
  numberType: "Real64", value: -1.25, step: 0.25, precision: 2
}
      </pre>
      <p>
      A fractional Integer64 value, an out-of-range initial value, reversed
      bounds, a zero or negative step, precision on an Integer64 field, and
      unknown entries are semantical errors during reading.
      </p>
      <p>
      Both input definition types are named widgets that may be referenced in
      a panel's ordered children list. Neither permits inline definitions or
      defines reference-valued entries. Their text and number entries are
      literal values, not definition names.
      </p>

      <h3>UI.Panel</h3>
      <p>
      Type name: <code>"UI.Panel"</code>. A container that selects its layout
      algorithm independently of the child list. The current implementation
      supports a nested <code>UI.StackLayout</code> map; other layout types are
      rejected. The layout is initially measured and arranged after the children
      have been instantiated. Geometry changes invalidate layout, while child
      visibility controls both rendering and input routing.
      </p>
      <pre>
"type"                   : "UI.Panel"
"name"                   : &lt;string&gt;
"left"                   : &lt;number&gt; // Integer32
"bottom"                 : &lt;number&gt; // Integer32
"width"                  : &lt;number&gt; // Natural32
"height"                 : &lt;number&gt; // Natural32
"sizePolicy"             : "Content" | "Fixed" // optional, default Content
"children"               : &lt;list of strings&gt; // ordered definition references
"backgroundModel"        : &lt;string&gt; // optional ADL Model definition name
"backgroundBorderWidth"  : &lt;number&gt; // optional Natural32, default 0
"layout" : {
  "type"                 : "UI.StackLayout"
  "orientation"          : "Vertical" | "Horizontal"
  "gap"                  : &lt;number&gt; // optional Integer32, default 0, nonnegative
  "paddingLeft"          : &lt;number&gt; // optional Integer32, default 0, nonnegative
  "paddingBottom"        : &lt;number&gt; // optional Integer32, default 0, nonnegative
  "paddingRight"         : &lt;number&gt; // optional Integer32, default 0, nonnegative
  "paddingTop"           : &lt;number&gt; // optional Integer32, default 0, nonnegative
  "mainAlignment"        : &lt;string&gt; // optional, default "Center"
  "crossAlignment"       : &lt;string&gt; // optional, default "Center"
}
      </pre>
      <p>
      <code>sizePolicy: "Content"</code> measures the panel from its children
      and layout padding (the existing default). <code>sizePolicy: "Fixed"</code>
      instead uses the panel's explicit <code>width</code> and
      <code>height</code> as its desired size, while still measuring and arranging
      its children. This is a persistent sizing behavior, not a migration flag.
      It is useful for tabbed content areas whose dimensions must not change
      when children are added or removed.
      </p>
      <p>
      For <code>UI.Panel</code>, alignment must be one of
      <code>Start</code>, <code>Center</code>, <code>End</code>, or
      <code>Stretch</code>. A stack layout does not own its children.
      </p>

      <h4 id="ui-panel-stack-orientation">Stack orientation</h4>
      <p>
      A <code>Vertical</code> stack places children from top to bottom. A
      <code>Horizontal</code> stack places children from left to right.
      The main axis follows this direction; the cross axis is perpendicular
      to it. Children retain the order of their <code>children</code> list.
      The diagrams omit margins and padding for clarity.
      </p>
      <figure>
        <img src="images/stack-orientation.svg" alt="Vertical versus horizontal StackLayout child arrangement" width="720" style="max-width: 100%; height: auto">
        <figcaption>Orientation determines the stacking direction, not the order of definitions elsewhere in the asset.</figcaption>
      </figure>

      <h4 id="ui-panel-cross-alignment">Cross-axis alignment</h4>
      <p>
      In a vertical stack, <code>crossAlignment</code> acts horizontally.
      <code>Start</code>, <code>Center</code>, and <code>End</code> position a
      child within the available cross-axis space. <code>Stretch</code> sizes
      the arranged child to fill that space; it does not change the child's
      requested size. The horizontal case follows the same rule with the
      axes exchanged.
      </p>
      <figure>
        <img src="images/cross-alignment.svg" alt="Start, Center, End and Stretch cross-axis alignment" width="720" style="max-width: 100%; height: auto">
        <figcaption>Alignment positions or stretches the child inside the space left after margins and padding.</figcaption>
      </figure>

      <h4 id="ui-panel-size-policy-illustration">Panel size policy</h4>
      <p>
      <code>sizePolicy: "Content"</code> derives the panel's desired size
      from its children and layout spacing. <code>sizePolicy: "Fixed"</code>
      keeps the panel's specified width and height as its desired size,
      even when the children change. This is a policy of the panel itself,
      not a per-child sizing rule.
      </p>
      <figure>
        <img src="images/panel-size-policy.svg" alt="Content-sized versus fixed-sized UI panels" width="720" style="max-width: 100%; height: auto">
        <figcaption>Schematic desired-size behavior; drawings do not imply any particular pixel dimensions.</figcaption>
      </figure>
      <p>
      <code>backgroundModel</code> optionally refers to a model definition used
      to render the panel background before its children. The optional
      <code>backgroundBorderWidth</code> controls the model-backed frame's border
      and defaults to zero. A missing or
      non-model background reference is a semantic error during node creation.
      </p>
      <p>
      An optional <code>childLayouts</code> list overrides margins and cross-axis
      alignment for selected child names. Names must occur exactly once in
      <code>children</code> and may not be repeated in <code>childLayouts</code>.
      Unspecified margins default to zero; an unspecified cross-axis alignment
      inherits the layout's <code>crossAlignment</code>. Negative margins,
      unknown names, and unknown properties are invalid. Child visibility and
      main-axis sizing can also be configured.
      </p>
      <pre>
"childLayouts" : [ // optional
  { "name" : "Options.Toggle.VSync", "marginLeft" : 384 },
  { "name" : "Options.Button.Apply", "marginRight" : 120, "crossAlignment" : "End", "mainAxisPolicy" : "Fixed", "mainAxisExtent" : 120 },
  { "name" : "Options.Slider.Volume", "mainAxisPolicy" : "Weight", "weight" : 2, "visibility" : "Hidden" }
]
      </pre>
      <p>
      Per-child fields are <code>marginLeft</code>, <code>marginBottom</code>,
      <code>marginRight</code>, <code>marginTop</code> (optional nonnegative
      Integer32 values), and <code>crossAlignment</code> (an optional alignment
      string). Runtime changes to child collections use the same container slot
      mechanism, while these ADL overrides apply at initial construction.
      </p>
      <p>
      The optional <code>visibility</code> is <code>"Visible"</code> (default),
      <code>"Hidden"</code>, or <code>"Collapsed"</code>. Visible children
      participate in layout, rendering, and input. Hidden children retain
      measured size, margins, and inter-child gaps, but are not rendered or
      interactive. Collapsed children remain owned by the container, but
      contribute no measured size or gap and are not rendered or interactive.
      </p>
      <figure>
        <img src="images/slot-visibility.svg" alt="Visible, Hidden and Collapsed child layout slots" width="720" style="max-width: 100%; height: auto">
        <figcaption>The dashed region indicates layout space retained by Hidden; it is not a rendered widget.</figcaption>
      </figure>
      <p>
      The optional <code>mainAxisPolicy</code> is <code>"Content"</code>
      (default), <code>"Fixed"</code>, or <code>"Weight"</code>. The main axis
      is height in Vertical stacks and width in Horizontal stacks.
      Content uses the child's desired extent and accepts neither
      <code>mainAxisExtent</code> nor <code>weight</code>. Fixed requires a
      nonnegative Integer32 <code>mainAxisExtent</code> and no weight.
      Weight requires a positive Integer32 <code>weight</code> and no
      mainAxisExtent. An extent or weight without its corresponding policy,
      an unknown string, or an incompatible combination is invalid.
      </p>
      <p>
      Weighted children retain their intrinsic desired main-axis size as a
      minimum and share only positive surplus after reserving content/fixed
      extents, margins, and gaps. Remainder pixels are distributed
      deterministically in child order. When space is insufficient, weighted
      children are not shrunk below their intrinsic size.
      </p>
      <figure>
        <img src="images/weighted-sizing.svg" alt="Content, Fixed and Weight allocation of horizontal space" width="720" style="max-width: 100%; height: auto">
        <figcaption>Weighted expansion preserves intrinsic sizes.</figcaption>
      </figure>
      <p>
      </p>


      <h4 id="ui-panel-spacing-illustration">Padding, margins, and gaps</h4>
      <p>
      Padding separates the stack's content area from the panel border.
      Per-child margins reserve space outside the corresponding child.
      The <code>gap</code> separates adjacent participating children along
      the main axis. In this horizontal example, the three kinds of spacing
      are shown independently; the drawing is illustrative rather than a
      declaration of exact pixel values.
      </p>
      <figure>
        <img src="images/stack-spacing.svg" alt="Panel padding, per-child margins and inter-child gap" width="720" style="max-width: 100%; height: auto">
        <figcaption>Padding belongs to the layout; margins belong to child slots; the gap belongs to the stack-wide settings.</figcaption>
      </figure>

      <h3>UI.SegmentedChoice</h3>
      <p>Type name: <code>"UI.SegmentedChoice"</code>. A user-interface control that offers a choice among labeled segments.</p>
      <pre>
"type"           : "UI.SegmentedChoice"
"name"           : &lt;string&gt;
"left"           : &lt;number&gt;   // Integer32
"bottom"         : &lt;number&gt;   // Integer32
"width"          : &lt;number&gt;   // Natural32
"height"         : &lt;number&gt;   // Natural32
"selectedIndex"  : &lt;number&gt;   // Natural32
"labels"         : &lt;list of strings&gt;   // the segment labels
"pixelSize"      : &lt;number&gt;   // optional, Natural32, defaults to 24
"borderWidth"    : &lt;number&gt;   // optional, Natural32, defaults to 0
"borderRed"      : &lt;number&gt;   // optional, Natural8, defaults to 87
"borderGreen"    : &lt;number&gt;   // optional, Natural8, defaults to 104
"borderBlue"     : &lt;number&gt;   // optional, Natural8, defaults to 118
      </pre>
      <p>
      The <code>labels</code> list holds the text of each segment in order; the
      <code>selectedIndex</code> entry selects one of them. The <code>labels</code>
      strings are segment text, not references.
      </p>

      <h3>UI.Slider</h3>
      <p>Type name: <code>"UI.Slider"</code>. A user-interface control that selects a value within a range.</p>
      <pre>
"type"    : "UI.Slider"
"name"    : &lt;string&gt;
"left"    : &lt;number&gt;   // Integer32
"bottom"  : &lt;number&gt;   // Integer32
"width"   : &lt;number&gt;   // Natural32
"height"  : &lt;number&gt;   // Natural32
"minimum" : &lt;number&gt;   // Real64
"maximum" : &lt;number&gt;   // Real64
"value"   : &lt;number&gt;   // Real64
"step"    : &lt;number&gt;   // Real64
      </pre>
      <p>
      The four range entries describe the selection interval and the increment the
      control snaps to. No entry of this definition is optional.
      </p>

      <h3>UI.Toggle</h3>
      <p>Type name: <code>"UI.Toggle"</code>. A user-interface control that is either on or off.</p>
      <pre>
"type"    : "UI.Toggle"
"name"    : &lt;string&gt;
"left"    : &lt;number&gt;   // Integer32
"bottom"  : &lt;number&gt;   // Integer32
"width"   : &lt;number&gt;   // Natural32
"height"  : &lt;number&gt;   // Natural32
"checked" : &lt;string&gt;   // Boolean
      </pre>

      <h3>Definitions without a reader</h3>
      <p>
      The <code>Arcadia.ADL</code> module defines three further user-interface
      definition types, <code>"Canvas"</code>, <code>"Container"</code>, and
      <code>"ScrollPanel"</code>, that share the container interface
      <code>"UI.Panel"</code> implements. No reader is registered for them, so an
      asset cannot carry them as its <code>type</code> entry; they occur only in the C
      interface of the module. This document does not specify their entries.
      </p>
