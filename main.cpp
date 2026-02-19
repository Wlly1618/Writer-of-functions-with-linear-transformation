#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>
#include <thread>
#include <algorithm>
using std::cout;
using std::cin;
using std::endl;
using std::vector;
using std::cos;
using std::sin;
using std::pow;

const int n = 20;

struct V3D 
{
  double x;
  double y;
  double z;
};

void t_lineal(vector<V3D> &fun, vector<V3D> &out, double angle)
{
  angle = angle * M_PI / 180.0;
  
  double m_rot[3][3] = {
    { cos(angle)  , 0 , sin(angle) },
    { 0           , 1 , 0          },
    { -sin(angle) , 0 , cos(angle) }
  };

  out.resize(fun.size());

  for (size_t k=0; k < fun.size(); k++)
  {
    double f[3] = { fun[k].x , fun[k].y  , fun[k].z  };
    double o[3] = { 0        , 0         , 0         };

    for (int i=0; i < 3; i++)
    {
      for (int j=0; j < 3; j++)
      {
        o[i] += m_rot[i][j] * f[j];
      }

      out[k].x = o[0];
      out[k].y = o[1];
      out[k].z = o[2];
    }
  }
}

void render_frame(const vector<V3D>& points)
{
  cout << "\033[H";
  const int width = 80;
  const int height = 50;

  double scale_x = 5.0;
  double scale_y = 1;

  int offset_x = width / 2;
  int offset_y = 5;

  for (int y = height - 1; y>=0; --y)
  {
    std::string c_line(width, ' ');

    for (const auto &p : points)
    {
      int screen_x = static_cast<int> (p.x * scale_x + offset_x);
      int screen_y = static_cast<int> (p.y * scale_y + offset_y);

      if (screen_y == y && screen_x >= 0 && screen_x < width)
      {
        c_line[screen_x] = '*';
      } 
    }

    cout << c_line << endl;
  }

  cout.flush();
}

void bucle()
{
  vector<V3D> fun(n);
  
  for (int i=0; i < n; i++)
  {
    fun[i].x = i-10;
    fun[i].y = pow(i-10, 2);
    fun[i].z = 0;
  }

  for (double angle = 0; angle <= 360; angle+=10)
  {
    vector<V3D> t_fun;
    t_lineal(fun, t_fun, angle);

    render_frame(t_fun);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
}

int main()
{
  for (int i=0; i < 10; i++) bucle();

  return 0;
}
