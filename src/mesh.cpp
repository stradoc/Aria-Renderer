#include "mesh.h"
#include <fstream>
#include <istream>
#include <optional>
#include <sstream>
#include <string>

static Mesh parseObj(std::istream &input)
{
  std::string line {};
  Mesh mesh {};
  while (std::getline(input, line))
  {
    std::istringstream ss(line);
    std::string word {};
    ss >> word;

    // vertex logic
    if (word == "v")
    {
      float x, y, z;
      ss >> x >> y >> z;
      Vector3 vert {x, y, z};
      mesh.verticies.push_back(vert);
    }

    // face logic:
    else if (word == "f")
    {
      std::vector<int> corners;
      std::string readWord;

      while (ss >> readWord)
      {
        // subtract one because the indicies start at 1 for objs.
        corners.push_back(std::stoi(readWord) - 1);
      }

      // fan out the faces
      // i starts with one, because we need to keep 0 as the anchor for fanning
      for (int i = 1; i + 1 < static_cast<int>(corners.size()); i++)
      {
        Face triFace {corners[0], corners[i], corners[i + 1]};
        mesh.faces.push_back(triFace);
      }
    }
  }
  return mesh;
}

// load an object from a path
std::optional<Mesh> loadObj(const std::string &path)
{
  std::ifstream file(path);
  if (!file)
  {
    return std::nullopt;
  }

  return parseObj(file);
}
