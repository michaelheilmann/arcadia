<@ include("./../../../Documentation/Commons/header-common.i"); @>
<link rel='stylesheet' href='<@ emit(siteAddress); @>/assets/cxx-doc.css?v=1'>
<link rel='canonical' href='<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/'>
<title>Michael Heilmann's Arcadia Engine Module Interface</title>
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
        <li><a href="#Arcadia_Engine_UI_TextInputNode">[MIL] Arcadia.Engine.UI.TextInputNode</a></li>
        <li><a href="#Arcadia_Engine_UI_TextEditState">[MIL] Arcadia.Engine.UI.TextEditState</a></li>
        <li><a href="#Arcadia_Engine_UI_NumericEditState">[MIL] Arcadia.Engine.UI.NumericEditState</a></li>
        <li><a href="#editable-input-notifications">Editable input notifications</a></li>
        <li><a href="#editable-input-slider">Slider synchronization</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Engine_Event">[MIL] Arcadia.Engine.Event</a></li>

        <@ include("./Module-Interface/Input/include.index"); @>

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
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Engine_Visuals_CullMode">Arcadia_Engine_Visuals_CullMode</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Engine_Visuals_DepthCompareFunction">Arcadia_Engine_Visuals_DepthCompareFunction</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Engine_Visuals_FillMode">[MIL] Arcadia.Engine.Visuals.FillMode</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Engine_Visuals_TextureAddressMode">Arcadia_Engine_Visuals_TextureAddressMode</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Engine_Visuals_TextureFilter">Arcadia_Engine_Visuals_TextureFilter</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Engine_Visuals_VertexElementSemantics">Arcadia_Engine_Visuals_VertexElementSemantics</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Engine_Visuals_VertexElementSyntactics">Arcadia_Engine_Visuals_VertexElementSyntactics</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Engine/Module-Interface/#Arcadia_Engine_Visuals_WindingMode">Arcadia_Engine_Visuals_WindingMode</a></li>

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
  <h1>Michael Heilmann's Arcadia Engine Module Interface</h1>
  <p>
  This is the documentation for Michael Heilmann's Arcadia Engine.
   Arcadia Engine exposes</p>
  <ul>
    <li>an uniform interface to modern visuals APIs like OpenGL 4.x, DirectX12, and Vulkan</li>
    <li>an uniform interface to modern audials APIs like OpenAL</li>
    <li>interactive rendering of ADL-based content using these APIs</li>
  </ul>
