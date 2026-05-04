
#include "cs225/PNG.h"
#include "FloodFilledImage.h"
#include "Animation.h"

#include "ImageTraversal.h"

#include "colorPicker/RainbowColorPicker.h"
#include "colorPicker/GradientColorPicker.h"
#include "colorPicker/GridColorPicker.h"
#include "colorPicker/SolidColorPicker.h"
#include "colorPicker/MyColorPicker.h"

using namespace cs225;

int main() {

  // @todo [Part 3]
  // - The code below assumes you have an Animation called `animation`
  // - The code provided below produces the `myFloodFill.png` file you must
  //   submit Part 3 of this assignment -- uncomment it when you're ready.
  
  PNG spyro;      spyro.readFromFile("../data/pacman.png");
  PNG i;      i.readFromFile("../data/i.png");
  PNG ftl;      ftl.readFromFile("../data/dune.png");
  
  FloodFilledImage ff_ftl(ftl);
  Traversals::ImageTraversal bfs(ftl, Point(40, 40), 0.5, {
    Traversals::bfs_add, Traversals::bfs_pop, Traversals::bfs_peek
  });

  Traversals::ImageTraversal dfs(ftl, Point(40, 40), 0.2, {
    Traversals::dfs_add, Traversals::dfs_pop, Traversals::dfs_peek
  });

  MyColorPicker mycolorpicker(spyro);
  ff_ftl.addFloodFill( dfs, mycolorpicker );
  MyColorPicker mycolorpicker2(i);
  ff_ftl.addFloodFill( dfs, mycolorpicker2 );

  // Animation animation = ff_ftl.animate(1000);
  Animation animation = ff_ftl.animate(5000);

  PNG lastFrame = animation.getFrame( animation.frameCount() - 1 );
  lastFrame.writeToFile("myFloodFill.png");
  animation.write("myFloodFill.gif");
  


  return 0;
}
