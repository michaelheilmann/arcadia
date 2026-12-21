  <@ include("./../../../Documentation/Commons/header-common.i"); @>

  <link rel='stylesheet' href='<@ emit(siteAddress); @>/assets/cxx-doc.css?v=5'>
  <link rel='canonical' href='<@ emit(siteAddress); @>/Arcadia/Collections/'>
  <title>Michael Heilmann's Arcadia Collections</title>
  <style>
  </style>
</head>
<body class="my-content-page-1">
  <header>
    <@ include("./../../../Documentation/Commons/mathjax-definitions.i"); @>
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
        <@ include("ArrayList/include.index"); @>
        <@ include("Collection/include.index"); @>
        <@ include("HashMap/include.index"); @>
        <@ include("HashSet/include.index"); @>
        <@ include("ImmutableHashMap/include.index"); @>
        <@ include("ImmutableList/include.index"); @>
        <@ include("ImmutableMap/include.index"); @>
        <@ include("ImmutableSet/include.index"); @>
        <@ include("List/include.index"); @>
        <@ include("Map/include.index"); @>
        <@ include("Set/include.index"); @>
        <@ include("Stack/include.index"); @>
      </ul>
    <@ include("./../../../Documentation/Commons/contents-panel-end.i"); @>
  </div>
