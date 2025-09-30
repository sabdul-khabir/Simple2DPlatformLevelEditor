#pragma once
#include <vector>
#include <string>
#include "SharedPlatformCode.h"

class LevelFileIO
{
   std::vector<std::string> lines;
   int curline;

   // Get value pass colon in a line
   const char* GetValue(void)
   {
      const char* ptr = strrchr(lines[curline].c_str(), ':');
      if (ptr == NULL) return NULL;
      return ptr + 1;
   }
public:
   bool Write(const char* filename)
   {
      todo;
   }

   bool Read(const char* filename)
   {
      FILE* fptr = NULL;
      errno_t err = fopen_s(&fptr, filename, "rt");
      if (err != 0)
      {
         return false;
      }

      curline = 0;
      lines.clear();

      char line_buffer[1024];
      // Read the file line by line using fgets()
      while (fgets(line_buffer, 1024, fptr) != NULL) {
         // Print the read line
        // printf("%s", line_buffer);
         lines.push_back(line_buffer);
      }

      fclose(fptr);
      fptr = NULL;

      return true;
   }

   void Reset(void)
   {
      curline = 0;
   }


   int GetInt(void)
   {
      const char* p = GetValue();
      if (p == NULL) return 0;

      return atoi(p);
   }

   void SetInt(int i)
   {
      lines.push_back(std::to_string(i));
   }

   double GetDouble(void)
   {
      const char* p = GetValue();
      if (p == NULL) return 0.0;

      return atof(p);
   }

   void SetDouble(double d)
   {
      lines.push_back(std::to_string(d));
   }

   float GetFloat(void)
   {
      return (float)GetDouble();
   }

   void SetFloat(float f)
   {
      SetDouble(f);
   }

   const char* GetString(void)
   {
      return GetValue();
   }

   void SetString(const char* s)
   {
      lines.push_back(s);
   }
};

class LevelFile
{
   static void LoadGeometryDefinition(GeometryDefinition& d, LevelFileIO& sr)
   {
      d.surface = (SurfaceType)sr.GetInt();

      d.topLeftX = sr.GetInt();  d.topLeftY = sr.GetInt();
      d.width = sr.GetInt(); d.height = sr.GetInt();
      d.shape = (GeometryType)sr.GetInt();
      d.scaleX = sr.GetFloat();  d.scaleY = sr.GetFloat();  d.scalePoint = (GeometryTransformPoint)sr.GetInt();
      d.skewAngleX = sr.GetFloat(); d.skewAngleY = sr.GetFloat(); d.skewPoint = (GeometryTransformPoint)sr.GetInt();
      d.rotAngle = sr.GetFloat(); d.rotPoint = (GeometryTransformPoint)sr.GetInt();

      d.moving = (bool)sr.GetInt();

      d.moveFuncX = (MovementType)sr.GetInt();  d.moveIntervalX = sr.GetInt();
      d.moveAmplitudeX = sr.GetDouble(); d.moveBaseX = sr.GetDouble();
      d.moveCropLowerX = sr.GetDouble();  d.moveCropUpperX = sr.GetDouble();
      d.moveCycleTypeX = (Animation::CycleType)sr.GetInt();

      d.moveFuncY = (MovementType)sr.GetInt(); d.moveIntervalY = sr.GetInt();
      d.moveAmplitudeY = sr.GetDouble(); d.moveBaseY = sr.GetDouble();
      d.moveCropLowerY = sr.GetDouble(); d.moveCropUpperY = sr.GetDouble();
      d.moveCycleTypeY = (Animation::CycleType)sr.GetInt();
   }

   static void SaveGeometryDefinition(const GeometryDefinition& d, LevelFileIO& sr)
   {
      todo
   }
public:
   int playerStartX;
   int playerStartY;
   int numWorldObjects;
   std::vector<GeometryDefinition> defs;

   char backgroundFilename[1024];
   char mediumgroundFilename[1024];

   bool Save(const char* filename, int version = 0)
   {
      LevelFileIO sr;

      sr.SetInt(version);
      sr.SetInt(playerStartX);
      sr.SetInt(playerStartY);

      sr.SetInt(numWorldObjects);
      for (int i = 0; i < numWorldObjects; i++)
      {
         auto def = defs[i];
         SaveGeometryDefinition(def, sr);
      }

      sr.SetString(backgroundFilename);
      sr.SetString(mediumgroundFilename);

      return sr.Write(filename);
   }
   bool Load(const char* filename)
   {
      LevelFileIO sr;
      if (!sr.Read(filename))
      {
         return false;
      }

      int version = sr.GetInt();
      playerStartX = sr.GetInt();
      playerStartY = sr.GetInt();
      numWorldObjects = sr.GetInt();

      defs.clear();
      for (int i = 0; i < numWorldObjects; i++)
      {
         GeometryDefinition def;
         LoadGeometryDefinition(def, sr);
         defs.push_back(def);
      }

      strcpy_s(backgroundFilename, 1000, sr.GetString());
      strcpy_s(mediumgroundFilename, 1000, sr.GetString());
   }
};