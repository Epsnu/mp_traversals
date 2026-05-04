#include <cmath>

#include "cs225/HSLAPixel.h"
#include "../Point.h"

#include "ColorPicker.h"
#include "MyColorPicker.h"

/**
 * MyColorPicker constructor
 */
MyColorPicker::MyColorPicker(const PNG & png) : png_(&png) {}

/**
 * Picks the color for pixel (x, y).
 *
 * The first color fades into the second color as you move from the initial
 * fill point, the center, to the radius. Beyond the radius, all pixels
 * should be just color2.
 *
 * You should calculate the distance between two points using the standard
 * euclidean distance formula.
 *
 * Then, scale each of the three channels (H, S, and L) from color1 to
 * color2 linearly from d = 0 to d = radius.
 *
 * @param x The x coordinate to pick a color for.
 * @param y The y coordinate to pick a color for.
 * @return The color selected for (x, y).
 */
HSLAPixel MyColorPicker::getColor(unsigned x, unsigned y) {
  x = x % png_->width();
  y = y % png_->height();

  return png_->getPixel(x,y);
}
