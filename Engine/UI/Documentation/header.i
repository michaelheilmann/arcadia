<@ include("./../../../Documentation/Commons/header-common.i"); @>
<link rel='stylesheet' href='<@ emit(siteAddress); @>/assets/cxx-doc.css?v=1'>
<link rel='canonical' href='<@ emit(siteAddress); @>/Arcadia/UI/'>
<title>Michael Heilmann's Arcadia UI</title>
<style>
</style>
</head>
<body class="my-content-page-1">
  <header>
    <div>
    <a href="<@ emit(siteAddress); @>/">Home</a>
    </div>
    <@ include("./../../../Documentation/Commons/contents-jump.i"); @>
  </header>
<main>
  <div class="left-column"></div>
  <div class="right-column">
    <@ include("./../../../Documentation/Commons/contents-panel-start.i"); @>
      <ul style="list-style: none">
        <li><a href="#editable-inputs">Editable text and numeric inputs</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Engine_UI_TextInputNode">[MIL] Arcadia.Engine.UI.TextInputNode</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_ApplicationEvent">[MIL] Arcadia.Visuals.ApplicationEvent</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia.Visuals.ApplicationEvent.construct">[MIL] Arcadia.Visuals.ApplicationEvent.construct</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_ApplicationQuitRequestedEvent">[MIL] Arcadia.Visuals.ApplicationQuitRequestedEvent</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia.Visuals.ApplicationQuitRequestedEvent.construct">[MIL] Arcadia.Visuals.ApplicationQuitRequestedEvent.construct</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_CanvasEvent">[MIL] Arcadia.Visuals.CanvasEvent</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia.Visuals.CanvasEvent.construct">[MIL] Arcadia.Visuals.CanvasEvent.construct</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_CanvasActivationStateChangedEvent">[MIL] Arcadia.Visuals.CanvasActivationStateChangedEvent</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia.Visuals.CanvasActivationStateChangedEvent.construct">[MIL] Arcadia.Visuals.CanvasActivationStateChangedEvent.construct</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_CanvasDPIChangedEvent">[MIL] Arcadia.Visuals.CanvasDPIChangedEvent</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia.Visuals.CanvasDPIChangedEvent.construct">[MIL] Arcadia.Visuals.CanvasDPIChangedEvent.construct</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_CanvasSizeChangedEvent">[MIL] ArcadiaVisuals.CanvasSizeChangedEvent</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia.Visuals.CanvasSizeChangedEvent.construct">[MIL] Arcadia.Visuals.CanvasSizeChangedEvent.construct</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_CullMode">Arcadia_Visuals_CullMode</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_DepthCompareFunction">Arcadia_Visuals_DepthCompareFunction</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_Event">[MIL] Arcadia.Visuals.Event</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_FillMode">Arcadia_Visuals_FillMode</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_KeyboardKey">Arcadia_Visuals_KeyboardKey</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_KeyboardKeyAction">Arcadia_Visuals_KeyboardKeyAction</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_KeyboardKeyEvent">[MIL] Arcadia.Visuals.KeyboardKeyEvent</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_KeyboardKeyEvent_construct">[MIL] Arcadia.Visuals.KeyboardKeyEvent.construct</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_KeyboardKeyEvent_getAction">[MIL] Arcadia.Visuals.KeyboardKeyEvent.getAction</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_KeyboardKeyEvent_getKey">[MIL] Arcadia.Visuals.KeyboardKeyEvent.getKey</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_MouseButtonAction">Arcadia_Visuals_MouseButtonAction</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_MouseButtonEvent">[MIL] Arcadia.Visuals.MouseButtonEvent</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_MouseButtonEvent_construct">[MIL] Arcadia.Visuals.MouseButtonEvent.construct</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_MousePointerAction">Arcadia_Visuals_MousePointerAction</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_MousePointerEvent">[MIL] Arcadia.Visuals.MousePointerEvent</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_MousePointerEvent_construct">[MIL] Arcadia.Visuals.MousePointerEvent.construct</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_PixelFormat">Arcadia_Visuals_PixelFormat</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_PixelFormat_getNumberOfComponents">Arcadia_Visuals_PixelFormat_getNumberOfComponents</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_PixelFormat_getNumberOfBytes">Arcadia_Visuals_PixelFormat_getNumberOfBytes</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_TextureAddressMode">Arcadia_Visuals_TextureAddressMode</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_TextureFilter">Arcadia_Visuals_TextureFilter</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_VertexElementSemantics">Arcadia_Visuals_VertexElementSemantics</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_VertexElementSyntactics">Arcadia_Visuals_VertexElementSyntactics</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_WindingMode">Arcadia_Visuals_WindingMode</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_WindowClosed">[MIL] Arcadia.Visuals.WindowClosed</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_WindowClosed_construct">[MIL] Arcadia.Visuals.WindowClosed.construct</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_WindowPositionChanged">[MIL] Arcadia.Visuals.WindowPositionChanged</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_WindowPositionChanged_construct">[MIL] Arcadia.Visuals.WindowPositionChanged.construct</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_WindowSizeChanged">[MIL] Arcadia.Visuals.WindowSizeChanged</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Visuals_WindowSizeChanged.construct">[MIL] Arcadia.Visuals.WindowSizeChanged.construct</a></li>
      </ul>
    <@ include("./../../../Documentation/Commons/contents-panel-end.i"); @>
  </div>
  <div class="center-column">
  <h1>Michael Heilmann's Arcadia Visuals</h1>
  <p>
  This is the documentation for Michael  Heilmann's Arcadia UI.
  Arcadia UI provides a user interface (windows, buttons, text fields, etc.) for <em>Michael Heilmann's Arcadia Engine</em>.
  </p>

  <p>
  UI Basics:
  A user interface consists of a UI canvas node in which UI widgets are placed.
  The UI canvas node has a width and height, which may change, depending on the context in which the UI canvas is used.
  For example, a UI canvas might resize according to the application's window inner size.
  A UI canvas / its contained UI controls should react reasonably to these size changees.
  </p>
