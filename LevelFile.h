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

      curline++;
      return ptr + 1;
   }

   void SetValue(const char* name, const std::string& value)
   {
      lines.push_back(std::string(name) + ":" + value);
      curline++;
   }
public:
   //Fill the lines array then call this to write them to a file
   bool Write(const char* filename)
   {
      FILE* fptr = NULL;
      errno_t err = fopen_s(&fptr, filename, "wt");
      if (err != 0)
      {
         return false;
      }

      curline = static_cast<int>(lines.size());

      for (int i = 0; i < curline; i++)
      {
         fputs(lines[i].c_str(), fptr);
      }
      
      fclose(fptr);
      fptr = NULL;

      return true;
   }
   //Read in lines that were written to a file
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
      while (fgets(line_buffer, 1024, fptr) != NULL) 
      {
         lines.push_back(line_buffer);
      }

      curline = lines.size();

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

   void SetInt(const char* name, int i)
   {
      SetValue(name, std::to_string(i));
   }

   double GetDouble(void)
   {
      const char* p = GetValue();
      if (p == NULL) return 0.0;

      return atof(p);
   }

   void SetDouble(const char* name, double d)
   {
      SetValue(name, std::to_string(d));
   }

   float GetFloat(void)
   {
      return (float)GetDouble();
   }

   void SetFloat(const char* name, float f)
   {
      SetDouble(name, f);
   }

   const char* GetString(void)
   {
      return GetValue();
   }

   void SetString(const char* name, const char* s)
   {
      SetValue(name, s);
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
      d.moveCycleTypeX = (SimpleAnimation::CycleType)sr.GetInt();

      d.moveFuncY = (MovementType)sr.GetInt(); d.moveIntervalY = sr.GetInt();
      d.moveAmplitudeY = sr.GetDouble(); d.moveBaseY = sr.GetDouble();
      d.moveCropLowerY = sr.GetDouble(); d.moveCropUpperY = sr.GetDouble();
      d.moveCycleTypeY = (SimpleAnimation::CycleType)sr.GetInt();
   }

   static void SaveGeometryDefinition(const GeometryDefinition& d, LevelFileIO& sr)
   {
      sr.SetInt("surface", (int)d.surface);

      sr.SetInt("topLeftX", d.topLeftX); sr.SetInt("topLeftY", d.topLeftY);
      sr.SetInt("width", d.width); sr.SetInt("height", d.height);
      sr.SetInt("shape", d.shape);
      sr.SetFloat("scaleX", d.scaleX); sr.SetFloat("scaleY", d.scaleY); sr.SetInt("scalePoint", d.scalePoint);
      sr.SetFloat("skewAngleX", d.skewAngleX); sr.SetFloat("skewAngleY", d.skewAngleY); sr.SetInt("skewPoint", d.skewPoint);
      sr.SetFloat("rotAngle", d.rotAngle); sr.SetInt("rotPoint", d.rotPoint);

      sr.SetInt("moving", d.moving);

      sr.SetInt("moveFuncX", d.moveFuncX); sr.SetInt("moveIntervalX", d.moveIntervalX);
      sr.SetDouble("moveAmplitudeX", d.moveAmplitudeX); sr.SetDouble("moveBaseX", d.moveBaseX);
      sr.SetDouble("moveCropLowerX", d.moveCropLowerX); ; sr.SetDouble("moveCropUpperX", d.moveCropUpperX);
      sr.SetInt("moveCycleTypeX", d.moveCycleTypeX);

      sr.SetInt("moveFuncY", d.moveFuncY); sr.SetInt("moveIntervalY", d.moveIntervalY);
      sr.SetDouble("moveAmplitudeY", d.moveAmplitudeY); sr.SetDouble("moveBaseY", d.moveBaseY);
      sr.SetDouble("moveCropLowerY", d.moveCropLowerY); ; sr.SetDouble("moveCropUpperY", d.moveCropUpperY);
      sr.SetInt("moveCycleTypeY", d.moveCycleTypeY);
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

      sr.SetInt("version", version);
      sr.SetInt("playerStartX", playerStartX);
      sr.SetInt("playerStartY", playerStartY);

      sr.SetInt("numWorldObjects", numWorldObjects);
      for (int i = 0; i < numWorldObjects; i++)
      {
         auto def = defs[i];
         SaveGeometryDefinition(def, sr);
      }

      sr.SetString("backgroundFilename", backgroundFilename);
      sr.SetString("mediumgroundFilename", mediumgroundFilename);

      return sr.Write(filename);
   }

   bool Load(const char* filename)
   {
      LevelFileIO sr;
      if (!sr.Read(filename))
      {
         return false;
      }

      sr.Reset();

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

      return true;
   }
};