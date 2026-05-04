#include "cs225/PNG.h"
#include <list>
#include <iostream>

#include "colorPicker/ColorPicker.h"
#include "ImageTraversal.h"

#include "Point.h"
#include "Animation.h"
#include "FloodFilledImage.h"

using namespace cs225;

/**
 * Constructs a new instance of a FloodFilledImage with a image `png`.
 * 
 * @param png The starting image of a FloodFilledImage
 */
FloodFilledImage::FloodFilledImage(const PNG & png) : image_(&png) {}

/**
 * Adds a FloodFill operation to the FloodFillImage.  This function must store the operation,
 * which will be used by `animate`.
 * 
 * @param traversal ImageTraversal used for this FloodFill operation.
 * @param colorPicker ColorPicker used for this FloodFill operation.
 */
void FloodFilledImage::addFloodFill(Traversals::ImageTraversal & traversal, ColorPicker & colorPicker) {
  // include which pixels are to be flood filled
  traversals_.push_back(&traversal);
  // include the data for the corresponding color for each pixel
  colors_.push_back(&colorPicker);
}

/**
 * Creates an Animation of frames from the FloodFill operations added to this object.
 * 
 * Each FloodFill operation added by `addFloodFill` is executed based on the order
 * the operation was added.  This is done by:
 * 1. Visiting pixels within the image based on the order provided by the ImageTraversal iterator and
 * 2. Updating each pixel to a new color based on the ColorPicker
 * 
 * While applying the FloodFill to the image, an Animation is created by saving the image
 * after every `frameInterval` pixels are filled.  To ensure a smooth Animation, the first
 * frame is always the starting image and the final frame is always the finished image.
 * 
 * (For example, if `frameInterval` is `4` the frames are:
 *   - The initial frame
 *   - Then after the 4th pixel has been filled
 *   - Then after the 8th pixel has been filled
 *   - ...
 *   - The final frame, after all pixels have been filled)
 * @param frameInterval how often to save frames of the animation
 */ 
Animation FloodFilledImage::animate(unsigned frameInterval) const
{
  // make copy of const png private member var.
  Animation animation;
  PNG image_cpy(image_->width(), image_->height());

  for (uint x = 0; x < image_->width(); ++x) {
    for (uint y = 0; y < image_->height(); ++y) {
      image_cpy.getPixel(x,y) = image_->getPixel(x,y);
    }
  }
  // start animation with base image
  animation.addFrame(image_cpy);


  // all floodfills
  uint count = 0;
  for (size_t i = 0; i < colors_.size(); ++i)
  {
    // color the image and save frames
    for (Point p : *traversals_[i])
    {
      // color pixel accordingly
      HSLAPixel& pixel = image_cpy.getPixel(p.x, p.y);
      pixel = colors_[i]->getColor(p.x, p.y);

      // add frame if needed
      ++count;
      if (count == frameInterval)
      {
        count = 0;
        animation.addFrame(image_cpy);
      }
    }
  }


  // end with filled image
  animation.addFrame(image_cpy);
  return animation;
}
