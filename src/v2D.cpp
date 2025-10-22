#ifndef V2D_H
#define V2D_H

struct v2D {
public:
  int X;
  int Y;

  v2D operator+(const v2D b) {
    auto r = v2D(X + b.X, Y + b.Y);

    return r;
  }

  v2D(int x, int y);
  v2D() {
    X = 0;
    Y = 0;
  }
};

inline v2D::v2D(int x, int y) {
  X = x;
  Y = y;
}
#endif