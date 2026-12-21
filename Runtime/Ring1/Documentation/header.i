  <@ include("./../../../Documentation/Commons/header-common.i"); @>

  <link rel='stylesheet' href='<@ emit(siteAddress); @>/assets/cxx-doc.css?v=5'>
  <link rel='canonical' href='<@ emit(siteAddress); @>/Arcadia/Ring1/'>
  <title>Michael Heilmann's Arcadia Ring 1</title>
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
        <li>Foundational types</li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_BooleanValue">Arcadia_BooleanValue</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_ForeignProcedureValue">Arcadia_ForeignProcedureValue</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Integer%2aValue">Arcadia_Integer*Value</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Integer%2aValue_NumberOfBits">Arcadia_Integer*Value_NumberOfBits</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Integer%2aValue_NumberOfBytes">Arcadia_Integer*Value_NumberOfBytes</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Integer%2aValue_Maximum">Arcadia_Integer*Value_Maximum</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Integer%2aValue_Minimum">Arcadia_Integer*Value_Minimum</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Integer%2aValue_Literal">Arcadia_Integer*Value_Literal</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Natural%2aValue">Arcadia_Natural*Value</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Natural%2aValue_NumberOfBits">Arcadia_Natural*Value_NumberOfBits</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Natural%2aValue_NumberOfBytes">Arcadia_Natural*Value_NumberOfBytes</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Natural%2aValue_Maximum">Arcadia_Natural*Value_Maximum</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Natural%2aValue_Minimum">Arcadia_Natural*Value_Minimum</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Natural%2aValue_Literal">Arcadia_Natural*Value_Literal</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_ObjectReferenceValue">Arcadia_ObjectReferenceValue</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Real%2aValue">Arcadia_Real*Value</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Real%2aValue_NumberOfBits">Arcadia_Real*Value_NumberOfBits</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Real%2aValue_NumberOfBytes">Arcadia_Real*Value_NumberOfBytes</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Real%2aValue_Maximum">Arcadia_Real*Value_Maximum</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Real%2aValue_Minimum">Arcadia_Real*Value_Minimum</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Real%2aValue_getBits">Arcadia_Real*Value_getBits</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Real%2aValue_isFinite">Arcadia_Real*Value_isFinite</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_SizeValue">Arcadia_SizeValue</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_SizeValue_NumberOfBits">Arcadia_SizeValue_NumberOfBits</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_SizeValue_NumberOfBytes">Arcadia_SizeValue_NumberOfBytes</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_SizeValue_Maximum">Arcadia_SizeValue_Maximum</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_SizeValue_Minimum">Arcadia_SizeValue_Minimum</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_SizeValue_Literal">Arcadia_SizeValue_Literal</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_VoidValue">Arcadia_VoidValue</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_VoidValue_NumberOfBits">Arcadia_VoidValue_NumberOfBits</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_VoidValue_NumberOfBytes">Arcadia_VoidValue_NumberOfBytes</a></li>

        <li>Union types</li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Value">Arcadia_Value</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Value_hash">Arcadia_Value_hash</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Value_isEqualTo">Arcadia_Value_isEqualTo</a></li>

        <li>Objects</li>
        <@ include("3.documentation.8.objects/Object/include.index"); @>
        <@ include("3.documentation.8.objects/ByteArray/include.index"); @>
        <@ include("3.documentation.8.objects/ByteArrayBuilder/include.index"); @>
        <@ include("3.documentation.8.objects/String/include.index"); @>
        <@ include("3.documentation.8.objects/StringBuilder/include.index"); @>

        <li>Numeric functions</li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_ceil%2a">Arcadia_ceil*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_clamp%2a">Arcadia_clamp*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_cos%2a">Arcadia_cos*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_countLeadingZeroes%2a">Arcadia_countLeadingZeroes*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_countSignificandBits%2a">Arcadia_countSignificandBits*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_countTrailingZeroes%2a">Arcadia_countTrailingZeroes*</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_floor%2a">Arcadia_floor*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_sqrt%2a">Arcadia_sqrt*</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_hash%2a">Arcadia_hash*</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_maximum%2a">Arcadia_maximum*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_minimum%2a">Arcadia_minimum*</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_nextPowerOfTwoGreaterThan%2a">Arcadia_nextPowerOfTwoGreaterThan*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_nextPowerOfTwoGreaterThanOrEqualTo%2a">Arcadia_nextPowerOfTwoGreaterThanOrEqualTo*</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_quotientRemainder%2a">Arcadia_quotientRemainder*</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_safeAdd%2a">Arcadia_safeAdd*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_safeAddFull%2a">Arcadia_safeAddFull*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_safeSubtract%2a">Arcadia_safeSubtract*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_safeMultiply%2a">Arcadia_safeMultiply*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_safeMultiplyFull%2a">Arcadia_safeMultiplyFull*</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_sin%2a">Arcadia_sin*</a></li>

        <li>Unicode functions</li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Unicode_EncodeCodePointCallbackContext">Arcadia_Unicode_EncodeCodePointCallbackContext</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Unicode_EncodeCodePointCallbackFunction">Arcadia_Unicode_EncodeCodePointCallbackFunction</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Unicode_encodeCodePointsUTF8">Arcadia_Unicode_encodeCodePointsUTF8</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Unicode_isUTF8">Arcadia_Unicode_isUTF8</a></li>

        <li>Memory functions</li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Memory_allocateUnmanaged">Arcadia_Memory_allocateUnmanaged</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Memory_compare">Arcadia_Memory_compare</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Memory_copy">Arcadia_Memory_copy</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Memory_deallocateUnmanaged">Arcadia_Memory_deallocateUnmanaged</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Memory_fill">Arcadia_Memory_fill</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Memory_reallocateUnmanaged">Arcadia_Memory_reallocateUnmanaged</a></li>

        <li>Miscellaneous functions</li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_getNumberOfCores">Arcadia_getNumberOfCores</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_getPageSize">Arcadia_getPageSize</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_getTickCount">Arcadia_getTickCount</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_CompilerC">Arcadia_Configuration_CompilerC</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_CompilerC_Gcc">Arcadia_Configuration_CompilerC_Gcc</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_CompilerC_Msvc">Arcadia_Configuration_CompilerC_Clang</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_CompilerC_Clang">Arcadia_Configuration_CompilerC_Msvc</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_Version_Major">Arcadia_Configuration_Version_Major</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_Version_Minor">Arcadia_Configuration_Version_Minor</a></li>

        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_OperatingSystem">Arcadia_Configuration_OperatingSystem</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_OperatingSystem_Cygwin">Arcadia_Configuration_OperatingSystem_Cygwin</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_OperatingSystem_Ios">Arcadia_Configuration_OperatingSystem_Ios</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_OperatingSystem_IosEmulator">Arcadia_Configuration_OperatingSystem_IosEmulator</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_OperatingSystem_Linux">Arcadia_Configuration_OperatingSystem_Linux</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_OperatingSystem_Macos">Arcadia_Configuration_OperatingSystem_Macos</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_OperatingSystem_Mingw">Arcadia_Configuration_OperatingSystem_Mingw</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_OperatingSystem_Msys">Arcadia_Configuration_OperatingSystem_Msys</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_OperatingSystem_Unix">Arcadia_Configuration_OperatingSystem_Unix</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_OperatingSystem_Windows">Arcadia_Configuration_OperatingSystem_Windows</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Configuration_OperatingSystem_IosEmulator">Arcadia_Configuration_OperatingSystem_IosEmulator</a></li>

        <li>Annotations</li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Likely">Arcadia_Likely</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_NoReturn">Arcadia_NoReturn</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_ThreadLocal">Arcadia_ThreadLocal</a></li>
        <li><a href="<@ emit(siteAddress); @>/Arcadia/Ring1/#Arcadia_Unlikely">Arcadia_Unlikely</a></li>

      </ul>
    <@ include("./../../../Documentation/Commons/contents-panel-end.i"); @>
  </div>
