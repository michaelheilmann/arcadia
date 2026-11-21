// Arcadia
// Copyright (C) 2024-2026 Michael Heilmann
//
// This program is free software: you can redistribute it and/or modify it under
// the terms of the GNU Affero General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option) any
// later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for more
// details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

#define ARCADIA_ADL_PRIVATE (1)
#include "Arcadia/ADL/Definitions/UI/TreeReader.module.h"

#include "Arcadia/ADL/Definitions/UI/Include.h"
#include "Arcadia/ADL/Reader.module.h"

#include <string.h>
#include <stdint.h>
#include <math.h>

#define MAP_SCHEMA_BEGIN(name) \
  "{ kind : \"Schema\", name : \"" name "\", definition : { kind : \"Map\", entries : ["
#define MAP_SCHEMA_END "] } }"
#define STRING_FIELD(name) \
  "{ kind : \"MapEntry\", name : \"" name "\", type : { kind : \"String\" } },"
#define NUMBER_FIELD(name) \
  "{ kind : \"MapEntry\", name : \"" name "\", type : { kind : \"Number\" } },"
#define ENUM_FIELD(name, values) \
  "{ kind : \"MapEntry\", name : \"" name "\", type : { kind : \"String\", enum : [" values "] } },"
#define OPTIONAL_ENUM_FIELD(name, values) \
  "{ kind : \"MapEntry\", name : \"" name "\", type : { kind : \"String\", enum : [" values "] }, optional : true },"
#define BOUNDED_NUMBER_FIELD(name, minimum, maximum) \
  "{ kind : \"MapEntry\", name : \"" name "\", type : { kind : \"Number\", minimum : " #minimum ", maximum : " #maximum " } },"
#define OPTIONAL_BOUNDED_NUMBER_FIELD(name, minimum, maximum) \
  "{ kind : \"MapEntry\", name : \"" name "\", type : { kind : \"Number\", minimum : " #minimum ", maximum : " #maximum " }, optional : true },"

#define LIST_FIELD(name) \
  "{ kind : \"MapEntry\", name : \"" name "\", type : { kind : \"List\", elements : { kind : \"String\" } } },"
#define OPTIONAL_NUMBER_FIELD(name) \
  "{ kind : \"MapEntry\", name : \"" name "\", type : { kind : \"Number\" }, optional : true },"
#define OPTIONAL_STRING_FIELD(name) \
  "{ kind : \"MapEntry\", name : \"" name "\", type : { kind : \"String\" }, optional : true },"

#define INPUT_GEOMETRY \
  STRING_FIELD("name") BOUNDED_NUMBER_FIELD("left", -2147483648, 2147483647) \
  BOUNDED_NUMBER_FIELD("bottom", -2147483648, 2147483647) \
  BOUNDED_NUMBER_FIELD("width", 0, 4294967295) BOUNDED_NUMBER_FIELD("height", 0, 4294967295)
#define INPUT_FLAGS \
  OPTIONAL_ENUM_FIELD("enabled", "\"true\", \"false\"") \
  OPTIONAL_ENUM_FIELD("readOnly", "\"true\", \"false\"")

static const char* TEXT_INPUT_SCHEMA =
  MAP_SCHEMA_BEGIN("UI.TextInput")
  ENUM_FIELD("type", "\"UI.TextInput\"") INPUT_GEOMETRY INPUT_FLAGS
  OPTIONAL_STRING_FIELD("text") MAP_SCHEMA_END;

static const char* NUMERIC_INPUT_SCHEMA =
  MAP_SCHEMA_BEGIN("UI.NumericInput")
  ENUM_FIELD("type", "\"UI.NumericInput\"") INPUT_GEOMETRY INPUT_FLAGS
  ENUM_FIELD("numberType", "\"Integer64\", \"Real64\"")
  NUMBER_FIELD("value") OPTIONAL_NUMBER_FIELD("minimum") OPTIONAL_NUMBER_FIELD("maximum")
  OPTIONAL_NUMBER_FIELD("step") OPTIONAL_BOUNDED_NUMBER_FIELD("precision", 0, 4294967295)
  MAP_SCHEMA_END;

// A second schema applies exact integer bounds before conversion.
static const char* INTEGER_INPUT_SCHEMA =
  MAP_SCHEMA_BEGIN("UI.NumericInput.Integer64")
  ENUM_FIELD("type", "\"UI.NumericInput\"") INPUT_GEOMETRY INPUT_FLAGS
  ENUM_FIELD("numberType", "\"Integer64\"")
  BOUNDED_NUMBER_FIELD("value", -9223372036854775808, 9223372036854775807)
  OPTIONAL_BOUNDED_NUMBER_FIELD("minimum", -9223372036854775808, 9223372036854775807)
  OPTIONAL_BOUNDED_NUMBER_FIELD("maximum", -9223372036854775808, 9223372036854775807)
  OPTIONAL_BOUNDED_NUMBER_FIELD("step", 1, 9223372036854775807)
  MAP_SCHEMA_END;

#undef INPUT_GEOMETRY
#undef INPUT_FLAGS

static const char* LABEL_SCHEMA =
  MAP_SCHEMA_BEGIN("UI.Label")
  ENUM_FIELD("type", "\"UI.Label\"") STRING_FIELD("name") BOUNDED_NUMBER_FIELD("left", -2147483648, 2147483647) BOUNDED_NUMBER_FIELD("bottom", -2147483648, 2147483647)
  BOUNDED_NUMBER_FIELD("width", 0, 4294967295) BOUNDED_NUMBER_FIELD("height", 0, 4294967295) STRING_FIELD("text")
  STRING_FIELD("horizontalAlignment") STRING_FIELD("verticalAlignment")
  BOUNDED_NUMBER_FIELD("red", 0, 255) BOUNDED_NUMBER_FIELD("green", 0, 255) BOUNDED_NUMBER_FIELD("blue", 0, 255) BOUNDED_NUMBER_FIELD("alpha", 0, 255)
  BOUNDED_NUMBER_FIELD("pixelSize", 0, 4294967295) MAP_SCHEMA_END;

// A panel contains children, while its layout map chooses their arrangement.
// This schema supports StackLayout; other strategies will gain their own maps.
static const char* PANEL_SCHEMA =
  MAP_SCHEMA_BEGIN("UI.Panel")
  ENUM_FIELD("type", "\"UI.Panel\"") STRING_FIELD("name") BOUNDED_NUMBER_FIELD("left", -2147483648, 2147483647) BOUNDED_NUMBER_FIELD("bottom", -2147483648, 2147483647)
  BOUNDED_NUMBER_FIELD("width", 0, 4294967295) BOUNDED_NUMBER_FIELD("height", 0, 4294967295) LIST_FIELD("children")
  OPTIONAL_ENUM_FIELD("sizePolicy", "\"Content\", \"Fixed\"")
  OPTIONAL_ENUM_FIELD("behavior", "\"TabBar\"") OPTIONAL_STRING_FIELD("selectedChild")
  OPTIONAL_STRING_FIELD("backgroundModel") OPTIONAL_BOUNDED_NUMBER_FIELD("backgroundBorderWidth", 0, 4294967295)
  "{ kind : \"MapEntry\", name : \"layout\", type : { kind : \"Map\", entries : ["
    ENUM_FIELD("type", "\"UI.StackLayout\"") ENUM_FIELD("orientation", "\"Vertical\", \"Horizontal\"")
    OPTIONAL_BOUNDED_NUMBER_FIELD("gap", 0, 2147483647) OPTIONAL_BOUNDED_NUMBER_FIELD("paddingLeft", 0, 2147483647)
    OPTIONAL_BOUNDED_NUMBER_FIELD("paddingBottom", 0, 2147483647) OPTIONAL_BOUNDED_NUMBER_FIELD("paddingRight", 0, 2147483647)
    OPTIONAL_BOUNDED_NUMBER_FIELD("paddingTop", 0, 2147483647) OPTIONAL_ENUM_FIELD("mainAlignment", "\"Start\", \"Center\", \"End\", \"Stretch\"")
    OPTIONAL_ENUM_FIELD("crossAlignment", "\"Start\", \"Center\", \"End\", \"Stretch\"")
  "] } },"
  // Named child overrides are optional and independent of child order.
  "{ kind : \"MapEntry\", name : \"childLayouts\", optional : true, "
    "type : { kind : \"List\", elements : { kind : \"Map\", entries : ["
      STRING_FIELD("name")
      OPTIONAL_BOUNDED_NUMBER_FIELD("marginLeft", 0, 2147483647) OPTIONAL_BOUNDED_NUMBER_FIELD("marginBottom", 0, 2147483647)
      OPTIONAL_BOUNDED_NUMBER_FIELD("marginRight", 0, 2147483647) OPTIONAL_BOUNDED_NUMBER_FIELD("marginTop", 0, 2147483647)
      OPTIONAL_ENUM_FIELD("crossAlignment", "\"Start\", \"Center\", \"End\", \"Stretch\"")
      OPTIONAL_ENUM_FIELD("visibility", "\"Visible\", \"Hidden\", \"Collapsed\"") OPTIONAL_ENUM_FIELD("mainAxisPolicy", "\"Content\", \"Fixed\", \"Weight\"")
      OPTIONAL_BOUNDED_NUMBER_FIELD("mainAxisExtent", 0, 2147483647) OPTIONAL_BOUNDED_NUMBER_FIELD("weight", 1, 2147483647)
    "] } } },"
  MAP_SCHEMA_END;

// Reuse the existing scroll-panel definition for dropdown popup lists.
// The read contract is strict and rejects unrecognized or malformed fields.
static const char* SCROLL_PANEL_SCHEMA =
  MAP_SCHEMA_BEGIN("UI.ScrollPanel")
  ENUM_FIELD("type", "\"UI.ScrollPanel\"") STRING_FIELD("name") BOUNDED_NUMBER_FIELD("left", -2147483648, 2147483647) BOUNDED_NUMBER_FIELD("bottom", -2147483648, 2147483647)
  BOUNDED_NUMBER_FIELD("width", 1, 4294967295) BOUNDED_NUMBER_FIELD("height", 1, 4294967295) BOUNDED_NUMBER_FIELD("contentWidth", 1, 4294967295)
  BOUNDED_NUMBER_FIELD("contentHeight", 1, 4294967295) LIST_FIELD("children")
  MAP_SCHEMA_END;

static const char* SEGMENTED_CHOICE_SCHEMA =
  MAP_SCHEMA_BEGIN("UI.SegmentedChoice")
  ENUM_FIELD("type", "\"UI.SegmentedChoice\"") STRING_FIELD("name") BOUNDED_NUMBER_FIELD("left", -2147483648, 2147483647) BOUNDED_NUMBER_FIELD("bottom", -2147483648, 2147483647)
  BOUNDED_NUMBER_FIELD("width", 0, 4294967295) BOUNDED_NUMBER_FIELD("height", 0, 4294967295) BOUNDED_NUMBER_FIELD("selectedIndex", 0, 4294967295) LIST_FIELD("labels")
  OPTIONAL_BOUNDED_NUMBER_FIELD("pixelSize", 0, 4294967295) OPTIONAL_BOUNDED_NUMBER_FIELD("borderWidth", 0, 4294967295)
  OPTIONAL_BOUNDED_NUMBER_FIELD("borderRed", 0, 255) OPTIONAL_BOUNDED_NUMBER_FIELD("borderGreen", 0, 255) OPTIONAL_BOUNDED_NUMBER_FIELD("borderBlue", 0, 255)
  MAP_SCHEMA_END;

static const char* SLIDER_SCHEMA =
  MAP_SCHEMA_BEGIN("UI.Slider")
  ENUM_FIELD("type", "\"UI.Slider\"") STRING_FIELD("name") BOUNDED_NUMBER_FIELD("left", -2147483648, 2147483647) BOUNDED_NUMBER_FIELD("bottom", -2147483648, 2147483647)
  BOUNDED_NUMBER_FIELD("width", 0, 4294967295) BOUNDED_NUMBER_FIELD("height", 0, 4294967295) NUMBER_FIELD("minimum") NUMBER_FIELD("maximum")
  NUMBER_FIELD("value") NUMBER_FIELD("step") MAP_SCHEMA_END;

static const char* TOGGLE_SCHEMA =
  MAP_SCHEMA_BEGIN("UI.Toggle")
  ENUM_FIELD("type", "\"UI.Toggle\"") STRING_FIELD("name") BOUNDED_NUMBER_FIELD("left", -2147483648, 2147483647) BOUNDED_NUMBER_FIELD("bottom", -2147483648, 2147483647)
  BOUNDED_NUMBER_FIELD("width", 0, 4294967295) BOUNDED_NUMBER_FIELD("height", 0, 4294967295) STRING_FIELD("checked") MAP_SCHEMA_END;

#undef MAP_SCHEMA_BEGIN
#undef MAP_SCHEMA_END
#undef STRING_FIELD
#undef NUMBER_FIELD
#undef LIST_FIELD
#undef OPTIONAL_NUMBER_FIELD
#undef OPTIONAL_STRING_FIELD
#undef ENUM_FIELD
#undef OPTIONAL_ENUM_FIELD
#undef BOUNDED_NUMBER_FIELD
#undef OPTIONAL_BOUNDED_NUMBER_FIELD

static Arcadia_String*
getTypeName
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_TreeReader* self
  );

static Arcadia_ADL_Definition*
read
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_TreeReader* self,
    Arcadia_ADL_Context* context,
    Arcadia_ADL_Definitions* definitions,
    Arcadia_DDL_Node* input
  );

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_TreeReader* self
  );

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_TreeReaderDispatch* self
  );

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_TreeReader* self
  );

static Arcadia_Real64Value
getReal64Value
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    Arcadia_String* key
  );

static Arcadia_DDL_NumberNode*
getNumberNodeOptional
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    Arcadia_String* key
  );

static Arcadia_Natural32Value
getNatural32ValueOptional
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    char const* key,
    Arcadia_Natural32Value defaultValue
  );

static Arcadia_Natural8Value
getNatural8ValueOptional
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    char const* key,
    Arcadia_Natural8Value defaultValue
  );

static Arcadia_DDL_MapNode*
getRequiredMap
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    char const* key
  )
{
  Arcadia_String* name = Arcadia_String_createFromCxxString(thread, key);
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)map->entries); i < n; ++i) {
    Arcadia_DDL_MapEntryNode* entry = (Arcadia_DDL_MapEntryNode*)Arcadia_List_getObjectReferenceValueCheckedAt(
      thread, map->entries, i, _Arcadia_DDL_MapEntryNode_getType(thread));
    Arcadia_Value expected = Arcadia_Value_makeObjectReferenceValue(name);
    if (Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)entry->key->value, &expected)) {
      if (Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)entry->value, _Arcadia_DDL_MapNode_getType(thread)))
        return (Arcadia_DDL_MapNode*)entry->value;
      break;
    }
  }
  Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
  Arcadia_Thread_jump(thread);
}

// The DDLS schema checks list/map types; this accessor handles absence.
static Arcadia_List*
getListValueOptional
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    char const* key
  )
{
  Arcadia_String* name = Arcadia_String_createFromCxxString(thread, key);
  Arcadia_Value expected = Arcadia_Value_makeObjectReferenceValue(name);
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)map->entries); i < n; ++i) {
    Arcadia_DDL_MapEntryNode* entry = (Arcadia_DDL_MapEntryNode*)Arcadia_List_getObjectReferenceValueCheckedAt(
      thread, map->entries, i, _Arcadia_DDL_MapEntryNode_getType(thread));
    if (Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)entry->key->value, &expected)) {
      if (!Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)entry->value, _Arcadia_DDL_ListNode_getType(thread))) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
        Arcadia_Thread_jump(thread);
      }
      return ((Arcadia_DDL_ListNode*)entry->value)->elements;
    }
  }
  return NULL;
}

static Arcadia_Integer32Value
getInteger32ValueOptional
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    char const* key,
    Arcadia_Integer32Value defaultValue
  )
{
  Arcadia_DDL_NumberNode* number = getNumberNodeOptional(thread, map, Arcadia_String_createFromCxxString(thread, key));
  return number ? Arcadia_String_toInteger32(thread, number->value) : defaultValue;
}

static Arcadia_BooleanValue
isAlignment
  (
    Arcadia_Thread* thread,
    Arcadia_String* value
  )
{
  return Arcadia_String_isEqualTo_pn(thread, value, "Start", 5) ||
         Arcadia_String_isEqualTo_pn(thread, value, "Center", 6) ||
         Arcadia_String_isEqualTo_pn(thread, value, "End", 3) ||
         Arcadia_String_isEqualTo_pn(thread, value, "Stretch", 7);
}

static Arcadia_ADL_UI_PanelChildCrossAlignment
parseChildAlignment
  (
    Arcadia_Thread* thread,
    Arcadia_String* value
  )
{
  if (Arcadia_String_isEqualTo_pn(thread, value, "Start", 5)) return Arcadia_ADL_UI_PanelChildCrossAlignment_Start;
  if (Arcadia_String_isEqualTo_pn(thread, value, "Center", 6)) return Arcadia_ADL_UI_PanelChildCrossAlignment_Center;
  if (Arcadia_String_isEqualTo_pn(thread, value, "End", 3)) return Arcadia_ADL_UI_PanelChildCrossAlignment_End;
  if (Arcadia_String_isEqualTo_pn(thread, value, "Stretch", 7)) return Arcadia_ADL_UI_PanelChildCrossAlignment_Stretch;
  Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
  Arcadia_Thread_jump(thread);
  return Arcadia_ADL_UI_PanelChildCrossAlignment_Center;
}

static const Arcadia_ObjectType_Operations _objectTypeOperations = {
  Arcadia_ObjectType_Operations_Initializer,
  .construct = (Arcadia_Object_ConstructCallbackFunction*)&constructImpl,
  .initializeDispatch = (Arcadia_ObjectDispatch_InitializeCallbackFunction*)&initializeDispatchImpl,
  .visit = (Arcadia_Object_VisitCallbackFunction*)&visitImpl,
};

static const Arcadia_TypeDescriptor_Operations _typeOperations = {
  Arcadia_TypeDescriptor_Operations_Initializer,
  .objectTypeOperations = &_objectTypeOperations,
};

Arcadia_defineObjectType(u8"Arcadia.ADL.UI.TreeReader", Arcadia_ADL_UI_TreeReader,
                         u8"Arcadia.ADL.Reader", Arcadia_ADL_Reader, &_typeOperations);

static Arcadia_String*
getTypeName
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_TreeReader* self
  )
{ return self->typeName; }

static void
invalidInput(Arcadia_Thread* thread)
{
  Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
  Arcadia_Thread_jump(thread);
}

static Arcadia_Value
inputNumber(Arcadia_Thread* thread, Arcadia_DDL_MapNode* map, char const* key, Arcadia_BooleanValue integer)
{
  Arcadia_DDL_NumberNode* node = getNumberNodeOptional(thread, map, Arcadia_String_createFromCxxString(thread, key));
  if (!node) return Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_Value result;
    if (integer) {
      result = Arcadia_Value_makeInteger64Value(Arcadia_String_toInteger64(thread, node->value));
    } else {
      Arcadia_Real64Value v = Arcadia_String_toReal64(thread, node->value);
      if (!isfinite(v)) invalidInput(thread);
      result = Arcadia_Value_makeReal64Value(v);
    }
    Arcadia_Thread_popJumpTarget(thread);
    return result;
  }
  Arcadia_Thread_popJumpTarget(thread);
  if (Arcadia_Thread_getStatus(thread) == Arcadia_Status_ConversionFailed) invalidInput(thread);
  Arcadia_Thread_jump(thread);
}

static Arcadia_BooleanValue
inputFlag(Arcadia_Thread* thread, Arcadia_DDL_MapNode* map, char const* key, Arcadia_BooleanValue fallback)
{
  Arcadia_String* value = Arcadia_ADL_Reader_getStringValueOptional(thread, map, Arcadia_String_createFromCxxString(thread, key));
  return value ? Arcadia_String_toBoolean(thread, value) : fallback;
}

static Arcadia_ADL_Definition*
read
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_TreeReader* self,
    Arcadia_ADL_Context* context,
    Arcadia_ADL_Definitions* definitions,
    Arcadia_DDL_Node* input
  )
{
  Arcadia_DDL_MapNode* map = (Arcadia_DDL_MapNode*)input;
  Arcadia_String* type = Arcadia_ADL_Reader_getStringValue(thread, map, Arcadia_String_createFromCxxString(thread, u8"type"));
  Arcadia_DDLS_ValidationContext_run(thread, self->validationContext, type, input);
  Arcadia_String* name = Arcadia_ADL_Reader_getStringValue(thread, map, Arcadia_String_createFromCxxString(thread, u8"name"));
  Arcadia_BooleanValue textInput = Arcadia_String_isEqualTo_pn(thread, type, "UI.TextInput", 12);
  Arcadia_BooleanValue numericInput = Arcadia_String_isEqualTo_pn(thread, type, "UI.NumericInput", 15);
  if (textInput || numericInput) {
    Arcadia_Integer32Value left = Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, "left"));
    Arcadia_Integer32Value bottom = Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, "bottom"));
    Arcadia_Natural32Value width = Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, "width"));
    Arcadia_Natural32Value height = Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, "height"));
    Arcadia_BooleanValue enabled = inputFlag(thread, map, "enabled", true);
    Arcadia_BooleanValue readOnly = inputFlag(thread, map, "readOnly", false);
    if (textInput) {
      Arcadia_String* text = Arcadia_ADL_Reader_getStringValueOptional(thread, map, Arcadia_String_createFromCxxString(thread, "text"));
      if (!text) text = Arcadia_String_createFromCxxString(thread, "");
      Arcadia_UnicodeCodePointReader* reader = (Arcadia_UnicodeCodePointReader*)Arcadia_ByteReader_UnicodeCodePointReader_create(thread,
        (Arcadia_ByteReader*)Arcadia_String_ByteReader_create(thread, text));
      while (Arcadia_UnicodeCodePointReader_hasValue(thread, reader)) {
        Arcadia_Natural32Value cp = Arcadia_UnicodeCodePointReader_getValue(thread, reader);
        if (!cp || cp == 10 || cp == 13 || cp == 0x85 || cp == 0x2028 || cp == 0x2029) invalidInput(thread);
        Arcadia_UnicodeCodePointReader_nextValue(thread, reader);
      }
      return (Arcadia_ADL_Definition*)Arcadia_ADL_UI_TextInputDefinition_create(thread, definitions, name,
        left, bottom, width, height, text, enabled, readOnly);
    }
    Arcadia_String* numberType = Arcadia_ADL_Reader_getStringValue(thread, map, Arcadia_String_createFromCxxString(thread, "numberType"));
    Arcadia_BooleanValue integer = Arcadia_String_isEqualTo_pn(thread, numberType, "Integer64", 9);
    if (integer) Arcadia_DDLS_ValidationContext_run(thread, self->validationContext,
      Arcadia_String_createFromCxxString(thread, "UI.NumericInput.Integer64"), input);
    Arcadia_Value value = inputNumber(thread, map, "value", integer);
    Arcadia_Value minimum = inputNumber(thread, map, "minimum", integer);
    Arcadia_Value maximum = inputNumber(thread, map, "maximum", integer);
    Arcadia_Value step = inputNumber(thread, map, "step", integer);
    Arcadia_DDL_NumberNode* precisionNode = getNumberNodeOptional(thread, map, Arcadia_String_createFromCxxString(thread, "precision"));
    Arcadia_Value precision = Arcadia_Value_makeVoidValue(Arcadia_VoidValue_Void);
    if (precisionNode) {
      if (integer) invalidInput(thread);
      precision = Arcadia_Value_makeNatural32Value(Arcadia_String_toNatural32(thread, precisionNode->value));
    }
    if (integer) {
      Arcadia_Integer64Value v = Arcadia_Value_getInteger64Value(&value);
      if ((!Arcadia_Value_isVoidValue(&minimum) && v < Arcadia_Value_getInteger64Value(&minimum)) ||
          (!Arcadia_Value_isVoidValue(&maximum) && v > Arcadia_Value_getInteger64Value(&maximum)) ||
          (!Arcadia_Value_isVoidValue(&step) && Arcadia_Value_getInteger64Value(&step) <= 0)) invalidInput(thread);
    } else {
      Arcadia_Real64Value v = Arcadia_Value_getReal64Value(&value);
      if ((!Arcadia_Value_isVoidValue(&minimum) && v < Arcadia_Value_getReal64Value(&minimum)) ||
          (!Arcadia_Value_isVoidValue(&maximum) && v > Arcadia_Value_getReal64Value(&maximum)) ||
          (!Arcadia_Value_isVoidValue(&step) && Arcadia_Value_getReal64Value(&step) <= 0)) invalidInput(thread);
    }
    return (Arcadia_ADL_Definition*)Arcadia_ADL_UI_NumericInputDefinition_create(thread, definitions, name,
      left, bottom, width, height, value, minimum, maximum, step, precision, enabled, readOnly);
  }

  Arcadia_Value labelType = Arcadia_Value_makeObjectReferenceValue(Arcadia_String_createFromCxxString(thread, u8"UI.Label"));
  Arcadia_Value panelType = Arcadia_Value_makeObjectReferenceValue(Arcadia_String_createFromCxxString(thread, u8"UI.Panel"));
  Arcadia_Value scrollPanelType = Arcadia_Value_makeObjectReferenceValue(Arcadia_String_createFromCxxString(thread, u8"UI.ScrollPanel"));
  Arcadia_Value segmentedChoiceType = Arcadia_Value_makeObjectReferenceValue(Arcadia_String_createFromCxxString(thread, u8"UI.SegmentedChoice"));
  Arcadia_Value sliderType = Arcadia_Value_makeObjectReferenceValue(Arcadia_String_createFromCxxString(thread, u8"UI.Slider"));
  Arcadia_Value toggleType = Arcadia_Value_makeObjectReferenceValue(Arcadia_String_createFromCxxString(thread, u8"UI.Toggle"));

  if (Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)type, &labelType)) {
    return (Arcadia_ADL_Definition*)Arcadia_ADL_UI_LabelDefinition_create(thread, definitions, name,
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"left")),
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"bottom")),
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"width")),
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"height")),
      Arcadia_ADL_Reader_getStringValue(thread, map, Arcadia_String_createFromCxxString(thread, u8"text")),
      Arcadia_ADL_Reader_getStringValue(thread, map, Arcadia_String_createFromCxxString(thread, u8"horizontalAlignment")),
      Arcadia_ADL_Reader_getStringValue(thread, map, Arcadia_String_createFromCxxString(thread, u8"verticalAlignment")),
      Arcadia_ADL_Reader_getNatural8Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"red")),
      Arcadia_ADL_Reader_getNatural8Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"green")),
      Arcadia_ADL_Reader_getNatural8Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"blue")),
      Arcadia_ADL_Reader_getNatural8Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"alpha")),
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"pixelSize")));
  }

  if (Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)type, &scrollPanelType)) {
    Arcadia_Natural32Value width = Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"width"));
    Arcadia_Natural32Value height = Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"height"));
    Arcadia_Natural32Value contentWidth = Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"contentWidth"));
    Arcadia_Natural32Value contentHeight = Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"contentHeight"));
    if (!width || !height || contentWidth < width || contentHeight < height) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
      Arcadia_Thread_jump(thread);
    }
    Arcadia_ADL_UI_ScrollPanelDefinition* definition = Arcadia_ADL_UI_ScrollPanelDefinition_create(thread, definitions, name,
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"left")),
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"bottom")),
      width, height, contentWidth, contentHeight);
    Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)definition);
    Arcadia_List* childNames = Arcadia_ADL_Reader_getListValue(thread, map, Arcadia_String_createFromCxxString(thread, u8"children"));
    for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)childNames); i < n; ++i) {
      Arcadia_DDL_StringNode* item = (Arcadia_DDL_StringNode*)Arcadia_List_getObjectReferenceValueCheckedAt(
        thread, childNames, i, _Arcadia_DDL_StringNode_getType(thread));
      Arcadia_ADL_UI_ContainerDefinition_addChildReference(thread, (Arcadia_Object*)definition, item->value);
    }
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    return (Arcadia_ADL_Definition*)definition;
  }

  if (Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)type, &panelType)) {
    Arcadia_DDL_MapNode* layout = getRequiredMap(thread, map, u8"layout");
    Arcadia_String* layoutType = Arcadia_ADL_Reader_getStringValue(thread, layout, Arcadia_String_createFromCxxString(thread, u8"type"));
    Arcadia_String* orientation = Arcadia_ADL_Reader_getStringValue(thread, layout, Arcadia_String_createFromCxxString(thread, u8"orientation"));
    Arcadia_String* mainAlignment = Arcadia_ADL_Reader_getStringValueOptional(thread, layout, Arcadia_String_createFromCxxString(thread, u8"mainAlignment"));
    Arcadia_String* crossAlignment = Arcadia_ADL_Reader_getStringValueOptional(thread, layout, Arcadia_String_createFromCxxString(thread, u8"crossAlignment"));
    Arcadia_String* sizePolicy = Arcadia_ADL_Reader_getStringValueOptional(thread, map, Arcadia_String_createFromCxxString(thread, u8"sizePolicy"));
    Arcadia_String* behavior = Arcadia_ADL_Reader_getStringValueOptional(thread, map, Arcadia_String_createFromCxxString(thread, u8"behavior"));
    Arcadia_String* selectedChild = Arcadia_ADL_Reader_getStringValueOptional(thread, map, Arcadia_String_createFromCxxString(thread, u8"selectedChild"));
    if ((behavior && !Arcadia_String_isEqualTo_pn(thread, behavior, "TabBar", 6)) ||
        (selectedChild && !behavior)) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
      Arcadia_Thread_jump(thread);
    }
    if (sizePolicy && !Arcadia_String_isEqualTo_pn(thread, sizePolicy, "Content", 7) &&
        !Arcadia_String_isEqualTo_pn(thread, sizePolicy, "Fixed", 5)) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
      Arcadia_Thread_jump(thread);
    }
    Arcadia_Integer32Value gap = getInteger32ValueOptional(thread, layout, u8"gap", 0);
    Arcadia_Integer32Value padLeft = getInteger32ValueOptional(thread, layout, u8"paddingLeft", 0);
    Arcadia_Integer32Value padBottom = getInteger32ValueOptional(thread, layout, u8"paddingBottom", 0);
    Arcadia_Integer32Value padRight = getInteger32ValueOptional(thread, layout, u8"paddingRight", 0);
    Arcadia_Integer32Value padTop = getInteger32ValueOptional(thread, layout, u8"paddingTop", 0);
    if (!Arcadia_String_isEqualTo_pn(thread, layoutType, "UI.StackLayout", 14) ||
        (!Arcadia_String_isEqualTo_pn(thread, orientation, "Vertical", 8) &&
         !Arcadia_String_isEqualTo_pn(thread, orientation, "Horizontal", 10)) ||
        gap < 0 || padLeft < 0 || padBottom < 0 || padRight < 0 || padTop < 0 ||
        (mainAlignment && !isAlignment(thread, mainAlignment)) ||
        (crossAlignment && !isAlignment(thread, crossAlignment))) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
      Arcadia_Thread_jump(thread);
    }
    Arcadia_ADL_UI_PanelDefinition* definition = Arcadia_ADL_UI_PanelDefinition_create(thread, definitions, name,
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"left")),
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"bottom")),
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"width")),
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"height")));
    Arcadia_SizeValue base = Arcadia_ValueStack_getSize(thread);
    Arcadia_JumpTarget jump;
    Arcadia_Thread_pushJumpTarget(thread, &jump);
    if (!Arcadia_JumpTarget_save(&jump)) {
      Arcadia_Thread_popJumpTarget(thread);
      Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
      Arcadia_Thread_jump(thread);
    }
    Arcadia_ValueStack_pushObjectReferenceValue(thread, (Arcadia_Object*)definition);
    definition->layoutType = layoutType;
    definition->sizePolicy = sizePolicy;
    definition->tabBehavior = behavior != NULL;
    definition->selectedChildName = selectedChild;
    definition->vertical = Arcadia_String_isEqualTo_pn(thread, orientation, "Vertical", 8);
    definition->gap = gap;
    definition->paddingLeft = padLeft;
    definition->paddingBottom = padBottom;
    definition->paddingRight = padRight;
    definition->paddingTop = padTop;
    definition->mainAlignment = mainAlignment ? mainAlignment : Arcadia_String_createFromCxxString(thread, u8"Center");
    definition->crossAlignment = crossAlignment ? crossAlignment : Arcadia_String_createFromCxxString(thread, u8"Center");
    definition->backgroundModelName = Arcadia_ADL_Reader_getStringValueOptional(thread, map,
      Arcadia_String_createFromCxxString(thread, u8"backgroundModel"));
    definition->backgroundBorderWidth = getNatural32ValueOptional(thread, map, u8"backgroundBorderWidth", 0);
    Arcadia_List* childNames = Arcadia_ADL_Reader_getListValue(thread, map, Arcadia_String_createFromCxxString(thread, u8"children"));
    Arcadia_SizeValue childCount = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)childNames);
    for (Arcadia_SizeValue i = 0; i < childCount; ++i) {
      Arcadia_DDL_StringNode* childName = (Arcadia_DDL_StringNode*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, childNames, i, _Arcadia_DDL_StringNode_getType(thread));
      Arcadia_ADL_UI_ContainerDefinition_addChildReference(thread, (Arcadia_Object*)definition, childName->value);
    }
    Arcadia_List* overrides = getListValueOptional(thread, map, u8"childLayouts");
    if (overrides && Arcadia_Collection_getSize(thread, (Arcadia_Collection*)overrides)) {
      if (!childCount || childCount > SIZE_MAX / sizeof(Arcadia_ADL_UI_PanelChildLayout)) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
        Arcadia_Thread_jump(thread);
      }
      definition->childLayouts = Arcadia_Memory_allocateUnmanaged(thread, childCount * sizeof(Arcadia_ADL_UI_PanelChildLayout));
      definition->childLayoutCount = childCount;
      memset(definition->childLayouts, 0, childCount * sizeof(Arcadia_ADL_UI_PanelChildLayout));
      for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)overrides); i < n; ++i) {
        Arcadia_DDL_MapNode* record = (Arcadia_DDL_MapNode*)Arcadia_List_getObjectReferenceValueCheckedAt(
          thread, overrides, i, _Arcadia_DDL_MapNode_getType(thread));
        Arcadia_String* childName = Arcadia_ADL_Reader_getStringValue(thread, record,
          Arcadia_String_createFromCxxString(thread, u8"name"));
        Arcadia_SizeValue targetIndex = childCount;
        Arcadia_Value expected = Arcadia_Value_makeObjectReferenceValue(childName);
        for (Arcadia_SizeValue j = 0; j < childCount; ++j) {
          Arcadia_DDL_StringNode* candidate = (Arcadia_DDL_StringNode*)Arcadia_List_getObjectReferenceValueCheckedAt(
            thread, childNames, j, _Arcadia_DDL_StringNode_getType(thread));
          if (Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)candidate->value, &expected)) {
            if (targetIndex != childCount) {
              Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
              Arcadia_Thread_jump(thread);
            }
            targetIndex = j;
          }
        }
        if (targetIndex == childCount || definition->childLayouts[targetIndex].configured) {
          Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
          Arcadia_Thread_jump(thread);
        }
        Arcadia_ADL_UI_PanelChildLayout* slot = &definition->childLayouts[targetIndex];
        slot->marginLeft = getInteger32ValueOptional(thread, record, u8"marginLeft", 0);
        slot->marginBottom = getInteger32ValueOptional(thread, record, u8"marginBottom", 0);
        slot->marginRight = getInteger32ValueOptional(thread, record, u8"marginRight", 0);
        slot->marginTop = getInteger32ValueOptional(thread, record, u8"marginTop", 0);
        if (slot->marginLeft < 0 || slot->marginBottom < 0 || slot->marginRight < 0 || slot->marginTop < 0) {
          Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
          Arcadia_Thread_jump(thread);
        }
        Arcadia_String* alignment = Arcadia_ADL_Reader_getStringValueOptional(thread, record,
          Arcadia_String_createFromCxxString(thread, u8"crossAlignment"));
        if (alignment) {
          slot->crossAlignment = parseChildAlignment(thread, alignment);
          slot->hasCrossAlignment = Arcadia_BooleanValue_True;
        }
        Arcadia_String* visibility = Arcadia_ADL_Reader_getStringValueOptional(thread, record,
          Arcadia_String_createFromCxxString(thread, u8"visibility"));
        if (visibility) {
          if (Arcadia_String_isEqualTo_pn(thread, visibility, "Visible", 7))
            slot->visibility = Arcadia_ADL_UI_PanelChildVisibility_Visible;
          else if (Arcadia_String_isEqualTo_pn(thread, visibility, "Hidden", 6))
            slot->visibility = Arcadia_ADL_UI_PanelChildVisibility_Hidden;
          else if (Arcadia_String_isEqualTo_pn(thread, visibility, "Collapsed", 9))
            slot->visibility = Arcadia_ADL_UI_PanelChildVisibility_Collapsed;
          else {
            Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
            Arcadia_Thread_jump(thread);
          }
        }
        Arcadia_String* policy = Arcadia_ADL_Reader_getStringValueOptional(thread, record,
          Arcadia_String_createFromCxxString(thread, u8"mainAxisPolicy"));
        Arcadia_BooleanValue hasExtent = getNumberNodeOptional(thread, record,
          Arcadia_String_createFromCxxString(thread, u8"mainAxisExtent")) != NULL;
        Arcadia_BooleanValue hasWeight = getNumberNodeOptional(thread, record,
          Arcadia_String_createFromCxxString(thread, u8"weight")) != NULL;
        if (policy) {
          if (Arcadia_String_isEqualTo_pn(thread, policy, "Content", 7))
            slot->mainAxisPolicy = Arcadia_ADL_UI_PanelChildMainAxisPolicy_Content;
          else if (Arcadia_String_isEqualTo_pn(thread, policy, "Fixed", 5))
            slot->mainAxisPolicy = Arcadia_ADL_UI_PanelChildMainAxisPolicy_Fixed;
          else if (Arcadia_String_isEqualTo_pn(thread, policy, "Weight", 6))
            slot->mainAxisPolicy = Arcadia_ADL_UI_PanelChildMainAxisPolicy_Weight;
          else {
            Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
            Arcadia_Thread_jump(thread);
          }
        }
        if ((slot->mainAxisPolicy == Arcadia_ADL_UI_PanelChildMainAxisPolicy_Content && (hasExtent || hasWeight)) ||
            (slot->mainAxisPolicy == Arcadia_ADL_UI_PanelChildMainAxisPolicy_Fixed && (!hasExtent || hasWeight)) ||
            (slot->mainAxisPolicy == Arcadia_ADL_UI_PanelChildMainAxisPolicy_Weight && (hasExtent || !hasWeight))) {
          Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
          Arcadia_Thread_jump(thread);
        }
        slot->mainAxisExtent = getInteger32ValueOptional(thread, record, u8"mainAxisExtent", 0);
        slot->weight = getInteger32ValueOptional(thread, record, u8"weight", 0);
        if (slot->mainAxisExtent < 0 ||
            (slot->mainAxisPolicy == Arcadia_ADL_UI_PanelChildMainAxisPolicy_Weight && slot->weight <= 0)) {
          Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
          Arcadia_Thread_jump(thread);
        }
        slot->configured = Arcadia_BooleanValue_True;
      }
    }
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_ValueStack_popValues(thread, Arcadia_ValueStack_getSize(thread) - base);
    return (Arcadia_ADL_Definition*)definition;
  }

  if (Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)type, &segmentedChoiceType)) {
    Arcadia_List* inputLabels = Arcadia_ADL_Reader_getListValue(thread, map, Arcadia_String_createFromCxxString(thread, u8"labels"));
    Arcadia_List* labels = (Arcadia_List*)Arcadia_ArrayList_create(thread);
    for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)inputLabels); i < n; ++i) {
      Arcadia_DDL_StringNode* label = (Arcadia_DDL_StringNode*)Arcadia_List_getObjectReferenceValueCheckedAt(thread, inputLabels, i, _Arcadia_DDL_StringNode_getType(thread));
      Arcadia_List_insertBackObjectReferenceValue(thread, labels, (Arcadia_Object*)label->value);
    }
    return (Arcadia_ADL_Definition*)Arcadia_ADL_UI_SegmentedChoiceDefinition_create(thread, definitions, name,
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"left")),
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"bottom")),
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"width")),
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"height")), labels,
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"selectedIndex")),
      getNatural32ValueOptional(thread, map, u8"pixelSize", 24),
      getNatural32ValueOptional(thread, map, u8"borderWidth", 0),
      getNatural8ValueOptional(thread, map, u8"borderRed", 87),
      getNatural8ValueOptional(thread, map, u8"borderGreen", 104),
      getNatural8ValueOptional(thread, map, u8"borderBlue", 118));
  }

  if (Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)type, &sliderType)) {
    return (Arcadia_ADL_Definition*)Arcadia_ADL_UI_SliderDefinition_create(thread, definitions, name,
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"left")),
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"bottom")),
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"width")),
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"height")),
      getReal64Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"minimum")),
      getReal64Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"maximum")),
      getReal64Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"value")),
      getReal64Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"step")));
  }

  if (Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)type, &toggleType)) {
    return (Arcadia_ADL_Definition*)Arcadia_ADL_UI_ToggleDefinition_create(thread, definitions, name,
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"left")),
      Arcadia_ADL_Reader_getInteger32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"bottom")),
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"width")),
      Arcadia_ADL_Reader_getNatural32Value(thread, map, Arcadia_String_createFromCxxString(thread, u8"height")),
      Arcadia_String_toBoolean(thread, Arcadia_ADL_Reader_getStringValue(thread, map, Arcadia_String_createFromCxxString(thread, u8"checked"))));
  }

  Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
  Arcadia_Thread_jump(thread);
}

static Arcadia_Real64Value
getReal64Value
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    Arcadia_String* key
  )
{
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)map->entries); i < n; ++i) {
    Arcadia_DDL_MapEntryNode* entry = (Arcadia_DDL_MapEntryNode*)Arcadia_List_getObjectReferenceValueCheckedAt(thread,
      (Arcadia_List*)map->entries, i, _Arcadia_DDL_MapEntryNode_getType(thread));
    Arcadia_Value expectedKey = Arcadia_Value_makeObjectReferenceValue(key);
    if (Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)entry->key->value, &expectedKey)) {
      if (!Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)entry->value, _Arcadia_DDL_NumberNode_getType(thread))) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
        Arcadia_Thread_jump(thread);
      }
      return Arcadia_String_toReal64(thread, ((Arcadia_DDL_NumberNode*)entry->value)->value);
    }
  }
  Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
  Arcadia_Thread_jump(thread);
}

static Arcadia_DDL_NumberNode*
getNumberNodeOptional
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    Arcadia_String* key
  )
{
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)map->entries); i < n; ++i) {
    Arcadia_DDL_MapEntryNode* entry = (Arcadia_DDL_MapEntryNode*)Arcadia_List_getObjectReferenceValueCheckedAt(thread,
      (Arcadia_List*)map->entries, i, _Arcadia_DDL_MapEntryNode_getType(thread));
    Arcadia_Value expectedKey = Arcadia_Value_makeObjectReferenceValue(key);
    if (Arcadia_Object_isEqualTo(thread, (Arcadia_Object*)entry->key->value, &expectedKey)) {
      if (!Arcadia_Object_isInstanceOf(thread, (Arcadia_Object*)entry->value, _Arcadia_DDL_NumberNode_getType(thread))) {
        Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
        Arcadia_Thread_jump(thread);
      }
      return (Arcadia_DDL_NumberNode*)entry->value;
    }
  }
  return NULL;
}

static Arcadia_Natural32Value
getNatural32ValueOptional
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    char const* key,
    Arcadia_Natural32Value defaultValue
  )
{
  Arcadia_DDL_NumberNode* number = getNumberNodeOptional(thread, map, Arcadia_String_createFromCxxString(thread, key));
  return number ? Arcadia_String_toNatural32(thread, number->value) : defaultValue;
}

static Arcadia_Natural8Value
getNatural8ValueOptional
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    char const* key,
    Arcadia_Natural8Value defaultValue
  )
{
  Arcadia_DDL_NumberNode* number = getNumberNodeOptional(thread, map, Arcadia_String_createFromCxxString(thread, key));
  return number ? Arcadia_String_toNatural8(thread, number->value) : defaultValue;
}

static void
constructImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_TreeReader* self
  )
{
  Arcadia_EnterConstructor(Arcadia_ADL_UI_TreeReader);
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  Arcadia_superTypeConstructor(thread, _type, self);
  if (0 != _numberOfArguments) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_NumberOfArgumentsInvalid);
    Arcadia_Thread_jump(thread);
  }
  Arcadia_DDLS_ValidationContext* validationContext = Arcadia_DDLS_ValidationContext_create(thread);
  const char* schemas[] = { TEXT_INPUT_SCHEMA, NUMERIC_INPUT_SCHEMA, INTEGER_INPUT_SCHEMA, LABEL_SCHEMA, PANEL_SCHEMA, SCROLL_PANEL_SCHEMA, SEGMENTED_CHOICE_SCHEMA, SLIDER_SCHEMA, TOGGLE_SCHEMA };
  for (Arcadia_SizeValue i = 0; i < sizeof(schemas) / sizeof(schemas[0]); ++i) {
    Arcadia_DDLS_DefaultReader* reader = Arcadia_DDLS_DefaultReader_create(thread);
    Arcadia_DDLS_SchemaNode* schema = (Arcadia_DDLS_SchemaNode*)Arcadia_DDLS_DefaultReader_run(thread, reader,
      Arcadia_ByteArray_createByteArray(thread, Arcadia_RuntimeByteArray_create(thread, schemas[i], strlen(schemas[i]))));
    Arcadia_DDLS_ValidationContext_addSchema(thread, validationContext, schema);
  }
  self->validationContext = validationContext;
  self->typeName = Arcadia_String_createFromCxxString(thread, u8"UI.Tree");
  Arcadia_LeaveConstructor(Arcadia_ADL_UI_TreeReader);
}

static void
initializeDispatchImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_TreeReaderDispatch* self
  )
{
  ((Arcadia_ADL_ReaderDispatch*)self)->getTypeName = (Arcadia_String* (*)(Arcadia_Thread*, Arcadia_ADL_Reader*))&getTypeName;
  ((Arcadia_ADL_ReaderDispatch*)self)->read = (Arcadia_ADL_Definition* (*)(Arcadia_Thread*, Arcadia_ADL_Reader*, Arcadia_ADL_Context*, Arcadia_ADL_Definitions*, Arcadia_DDL_Node*))&read;
}

static void
visitImpl
  (
    Arcadia_Thread* thread,
    Arcadia_ADL_UI_TreeReader* self
  )
{
  if (self->typeName) Arcadia_Object_visit(thread, (Arcadia_Object*)self->typeName);
  if (self->validationContext) Arcadia_Object_visit(thread, (Arcadia_Object*)self->validationContext);
}

Arcadia_ADL_UI_TreeReader*
Arcadia_ADL_UI_TreeReader_create
  (
    Arcadia_Thread* thread
  )
{
  _Arcadia_BeginCreate(Arcadia_ADL_UI_TreeReader);
  Arcadia_ValueStack_pushNatural8Value(thread, 0);
  _Arcadia_EndCreate(Arcadia_ADL_UI_TreeReader);
}
