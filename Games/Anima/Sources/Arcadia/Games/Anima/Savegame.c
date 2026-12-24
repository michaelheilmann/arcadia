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

#include "Arcadia/Games/Anima/Savegame.h"
#include "Arcadia/FileSystem/Include.h"
#include "Arcadia/DDL/Include.h"
#include "Arcadia/DDLS/Include.h"

static Arcadia_FilePath*
directory
  (
    Arcadia_Thread* thread,
    Arcadia_FileSystem* fs
  )
{
  Arcadia_FilePath* path = Arcadia_FileSystem_getSaveDirectory(thread, fs);
  Arcadia_FilePath_append(thread, path, Arcadia_FilePath_parseGeneric(thread, Arcadia_String_createFromCxxString(thread, u8"Anima")));
  return path;
}

static Arcadia_FilePath*
destination
  (
    Arcadia_Thread* thread,
    Arcadia_FilePath* dir
  )
{
  Arcadia_FilePath* path = Arcadia_FilePath_clone(thread, dir);
  Arcadia_FilePath_append(thread, path, Arcadia_FilePath_parseGeneric(thread, Arcadia_String_createFromCxxString(thread, u8"Savegame.ddl")));
  return path;
}

static Arcadia_ByteArray*
readBytes
  (
    Arcadia_Thread* thread,
    Arcadia_FileSystem* fs,
    Arcadia_FilePath* path
  )
{
  Arcadia_ByteArrayBuilder* bytes = Arcadia_FileSystem_getFileContents(thread, fs, path);
  return Arcadia_ByteArray_createByteArray(thread, Arcadia_RuntimeByteArray_create(thread,
    Arcadia_ByteArrayBuilder_getBytes(thread, bytes), Arcadia_ByteArrayBuilder_getNumberOfBytes(thread, bytes)));
}

static void
validate
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_Node* node
  )
{
  Arcadia_FileSystem* fs = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_FilePath* path = Arcadia_FilePath_parseGeneric(thread, Arcadia_String_createFromCxxString(thread, u8"Assets/Savegame.ddls"));
  Arcadia_DDLS_DefaultReader* reader = Arcadia_DDLS_DefaultReader_create(thread);
  Arcadia_DDLS_SchemaNode* schema = (Arcadia_DDLS_SchemaNode*)Arcadia_DDLS_DefaultReader_run(thread, reader, readBytes(thread, fs, path));
  Arcadia_DDLS_ValidationContext* context = Arcadia_DDLS_ValidationContext_create(thread);
  Arcadia_DDLS_ValidationContext_addSchema(thread, context, schema);
  Arcadia_DDLS_ValidationContext_run(thread, context, Arcadia_String_createFromCxxString(thread, u8"Anima.Savegame"), node);
}

static void
put
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    char const* name,
    Arcadia_Integer64Value value
  )
{
  Arcadia_DDL_NameNode* key = Arcadia_DDL_NameNode_create(thread, Arcadia_String_createFromCxxString(thread, name));
  Arcadia_DDL_NumberNode* number = Arcadia_DDL_NumberNode_createInteger64(thread, value);
  Arcadia_DDL_MapEntryNode* entry = Arcadia_DDL_MapEntryNode_create(thread, key, (Arcadia_DDL_Node*)number);
  Arcadia_List_insertBackObjectReferenceValue(thread, map->entries, (Arcadia_Object*)entry);
}

static Arcadia_Integer64Value
get
  (
    Arcadia_Thread* thread,
    Arcadia_DDL_MapNode* map,
    char const* name
  )
{
  Arcadia_Value key = Arcadia_Value_makeObjectReferenceValue(Arcadia_String_createFromCxxString(thread, name));
  for (Arcadia_SizeValue i = 0, n = Arcadia_Collection_getSize(thread, (Arcadia_Collection*)map->entries); i < n; ++i) {
    Arcadia_DDL_MapEntryNode* entry = (Arcadia_DDL_MapEntryNode*)Arcadia_List_getObjectReferenceValueAt(thread, map->entries, i);
    Arcadia_Value candidate = Arcadia_Value_makeObjectReferenceValue(entry->key->value);
    if (Arcadia_Value_isEqualTo(thread, &key, &candidate)) {
      return Arcadia_String_toInteger64(thread, ((Arcadia_DDL_NumberNode*)entry->value)->value);
    }
  }
  Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
  Arcadia_Thread_jump(thread);
  return 0;
}

static void
components
  (
    Arcadia_Thread* thread,
    Arcadia_Integer64Value timestamp,
    Arcadia_Integer64Value values[6]
  )
{
  Arcadia_PointInTime* time = Arcadia_PointInTime_create(thread, timestamp);
  values[0] = (Arcadia_Integer64Value)Arcadia_PointInTime_getYear(thread, time, Arcadia_TimeSpecification_Utc) + 1900;
  values[1] = Arcadia_PointInTime_getMonth(thread, time, Arcadia_TimeSpecification_Utc) + 1;
  values[2] = Arcadia_PointInTime_getDayOfMonth(thread, time, Arcadia_TimeSpecification_Utc) + 1;
  values[3] = Arcadia_PointInTime_getHour(thread, time, Arcadia_TimeSpecification_Utc);
  values[4] = Arcadia_PointInTime_getSecond(thread, time, Arcadia_TimeSpecification_Utc);
  values[5] = timestamp;
}

static char const* const keys[] = { "year", "month", "day", "hour", "second", "timestamp" };

Arcadia_BooleanValue
Arcadia_Games_Anima_Savegame_exists
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_FileSystem* fs = Arcadia_FileSystem_getOrCreate(thread);
  return Arcadia_FileSystem_regularFileExists(thread, fs, destination(thread, directory(thread, fs)));
}

void
Arcadia_Games_Anima_Savegame_create
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_FileSystem* fs = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_FilePath* dir = directory(thread, fs);
  Arcadia_FileSystem_createDirectoryFiles(thread, fs, dir);
  Arcadia_FilePath* path = destination(thread, dir);
  Arcadia_Integer64Value values[6];
  components(thread, Arcadia_TimeStamp_getNow(thread), values);
  Arcadia_DDL_MapNode* map = Arcadia_DDL_MapNode_create(thread);
  for (Arcadia_SizeValue i = 0; i < 6; ++i) put(thread, map, keys[i], values[i]);
  validate(thread, (Arcadia_DDL_Node*)map);
  Arcadia_ByteArrayBuilder* bytes = Arcadia_ByteArrayBuilder_create(thread);
  Arcadia_DataDefinitionLanguage_Unparser* unparser = Arcadia_DataDefinitionLanguage_Unparser_create(thread,
    (Arcadia_Unicode_Encoder*)Arcadia_Unicode_UTF8Encoder_create(thread));
  Arcadia_DataDefinitionLanguage_Unparser_run(thread, unparser, (Arcadia_DDL_Node*)map, bytes);
  Arcadia_FilePath* temporary = Arcadia_FileSystem_createTemporaryFileInDirectory(thread, fs, dir);
  Arcadia_JumpTarget jump;
  Arcadia_Thread_pushJumpTarget(thread, &jump);
  if (Arcadia_JumpTarget_save(&jump)) {
    Arcadia_FileSystem_setFileContents(thread, fs, temporary, bytes);
    Arcadia_FileSystem_replaceRegularFile(thread, fs, temporary, path);
    Arcadia_Thread_popJumpTarget(thread);
  } else {
    Arcadia_Status status = Arcadia_Thread_getStatus(thread);
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_pushJumpTarget(thread, &jump);
    if (Arcadia_JumpTarget_save(&jump)) {
      Arcadia_FileSystem_deleteRegularFile(thread, fs, temporary);
    }
    Arcadia_Thread_popJumpTarget(thread);
    Arcadia_Thread_setStatus(thread, status);
    Arcadia_Thread_jump(thread);
  }
}

Arcadia_Integer64Value
Arcadia_Games_Anima_Savegame_load
  (
    Arcadia_Thread* thread
  )
{
  Arcadia_FileSystem* fs = Arcadia_FileSystem_getOrCreate(thread);
  Arcadia_ByteArray* bytes = readBytes(thread, fs, destination(thread, directory(thread, fs)));
  Arcadia_UnicodeCodePointReader* input = (Arcadia_UnicodeCodePointReader*)Arcadia_ByteReader_UnicodeCodePointReader_create(thread,
    (Arcadia_ByteReader*)Arcadia_ByteArray_ByteReader_create(thread, bytes));
  Arcadia_DDL_Node* node = Arcadia_DDL_DefaultReader_run(thread, Arcadia_DDL_DefaultReader_create(thread), input);
  validate(thread, node);
  Arcadia_DDL_MapNode* map = (Arcadia_DDL_MapNode*)node;
  Arcadia_Integer64Value timestamp = get(thread, map, "timestamp");
  Arcadia_Integer64Value values[6];
  components(thread, timestamp, values);
  if (Arcadia_Collection_getSize(thread, (Arcadia_Collection*)map->entries) != 6) {
    Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
    Arcadia_Thread_jump(thread);
  }
  for (Arcadia_SizeValue i = 0; i < 6; ++i) {
    if (get(thread, map, keys[i]) != values[i]) {
      Arcadia_Thread_setStatus(thread, Arcadia_Status_SemanticalError);
      Arcadia_Thread_jump(thread);
    }
  }
  return timestamp;
}
