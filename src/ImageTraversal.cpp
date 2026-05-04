#include <cmath>
#include <iterator>
#include <iostream>

#include "cs225/HSLAPixel.h"
#include "cs225/PNG.h"
#include "Point.h"
#include <stdexcept>
#include <algorithm>

#include "ImageTraversal.h"

namespace Traversals {
  /**
  * Calculates a metric for the difference between two pixels, used to
  * calculate if a pixel is within a tolerance.
  *
  * @param p1 First pixel
  * @param p2 Second pixel
  * @return the difference between two HSLAPixels
  */
  double calculateDelta(const HSLAPixel & p1, const HSLAPixel & p2) {
    double h = fabs(p1.h - p2.h);
    double s = p1.s - p2.s;
    double l = p1.l - p2.l;

    // Handle the case where we found the bigger angle between two hues:
    if (h > 180) { h = 360 - h; }
    h /= 360;

    return sqrt((h*h) + (s*s) + (l*l));
  }
  
  /**
  * Adds a Point for the bfs traversal to visit at some point in the future.
  * @param work_list the deque storing a list of points to be processed
  * @param point the point to be added
  */
  void bfs_add(std::deque<Point> & work_list, const Point & point) {
    work_list.push_back(point);
  }

  /**
  * Removes the current Point in the bfs traversal
  * @param work_list the deque storing a list of points to be processed
  */
  void bfs_pop(std::deque<Point> & work_list) {
    work_list.pop_front();
  }

  /**
   * Returns the current Point in the bfs traversal
   * @param work_list the deque storing a list of points to be processed
   * @return the current Point 
   */
  Point bfs_peek(std::deque<Point> & work_list) {
    return work_list.front();
  }

  /**
  * Adds a Point for the dfs traversal to visit at some point in the future.
  * @param work_list the deque storing a list of points to be processed
  * @param point the point to be added
  */
  void dfs_add(std::deque<Point> & work_list, const Point & point) {
    work_list.push_back(point);
  }

  /**
  * Removes the current Point in the dfs traversal
  * @param work_list the deque storing a list of points to be processed
  */
  void dfs_pop(std::deque<Point> & work_list) {
    work_list.pop_back();
  }

  /**
   * Returns the current Point in the dfs traversal
   * @param work_list the deque storing a list of points to be processed
   * @return the current Point 
   */
  Point dfs_peek(std::deque<Point> & work_list) {
    return work_list.back();
  }

  /**
  * Initializes a ImageTraversal on a given `png` image,
  * starting at `start`, and with a given `tolerance`.
  * @param png The image this traversal is going to traverse
  * @param start The start point of this traversal
  * @param tolerance If the current point is too different (difference larger than tolerance) with the start point,
  * it will not be included in this traversal
  * @param fns the set of functions describing a traversal's operation
  */
  ImageTraversal::ImageTraversal(const PNG & png, const Point & start, double tolerance, TraversalFunctions fns)
    : image_(&png), start_(&start), tol_(tolerance), fns_(fns) {}

  /**
  * Returns an iterator for the traversal starting at the first point.
  */
  ImageTraversal::Iterator ImageTraversal::begin()
  {
    return Iterator(*this);
  }

  /**
  * Returns an iterator for the traversal one past the end of the traversal.
  */
  ImageTraversal::Iterator ImageTraversal::end() {
    // return iterator with an empty deque
    return ImageTraversal::Iterator();
  }

  /**
  * Default iterator constructor.
  */
  ImageTraversal::Iterator::Iterator() : image_(nullptr), start_(nullptr), tol_(0.0) {
  }

  ImageTraversal::Iterator::Iterator(ImageTraversal & traversal)
  : image_(traversal.image_), start_(traversal.start_), tol_(traversal.tol_), fns_(traversal.fns_) {
    if (image_ && start_)
    {
      work_list_.push_back(*start_);
      std::vector<std::vector<int>> visited(image_->width(),std::vector<int>(image_->height(),0));
      visited_ = visited;
    }
  }


  /**
  * Iterator increment operator.
  *
  * Advances the traversal of the image.
  */
  ImageTraversal::Iterator & ImageTraversal::Iterator::operator++()
  {
    if (work_list_.empty()) return *this;

    // get rid of current point from work list
    Point curr = fns_.peek(work_list_);
    fns_.pop(work_list_);

    visited_[curr.x][curr.y] += 1;
    
    // erase doubled up instances of curr pt
    work_list_.erase(
      std::remove_if(work_list_.begin(), work_list_.end(), [&](const Point& p){return p==curr;}), work_list_.end()
    );


    // generate neighbors of current position
    Point right ( curr.x + 1, curr.y     );
    Point below( curr.x,     curr.y + 1 );
    Point left  ( curr.x - 1, curr.y     );
    Point above   ( curr.x,     curr.y - 1 );
    std::vector<Point> neighbors = {right, below, left, above};
    

    // check each point
    for (const Point& neighbor : neighbors)
    {
      // check bounds
      if (neighbor.x >= image_->width() || neighbor.y >= image_->height()) continue;

      // check whether point has already been visited by iterator
      if (visited_[neighbor.x][neighbor.y] > 0) continue;
      
      // check tolerance
      const HSLAPixel &startPixel = image_->getPixel(start_->x,start_->y);
      const HSLAPixel &neighborPixel = image_->getPixel(neighbor.x,neighbor.y);
      double delta = calculateDelta(startPixel,neighborPixel);
      if (delta >= tol_) continue;
      
      // if valid, add to work list
      fns_.add(work_list_, neighbor);
      // add to visited so we don't double up
      if (fns_.add == bfs_add) visited_[neighbor.x][neighbor.y] += 1;
    }

    return *this;
  }

  /**
  * Iterator accessor operator.
  *
  * Accesses the current Point in the ImageTraversal.
  */
  Point ImageTraversal::Iterator::operator*() {
    // simply return the current point in the traversal
    return fns_.peek(work_list_);
  }

  /**
  * Iterator inequality operator.
  *
  * Determines if two iterators are not equal.
  */
  bool ImageTraversal::Iterator::operator!=(const ImageTraversal::Iterator &other) {
    return !(work_list_.empty() && other.work_list_.empty());
  }

  /**
   * Iterator size function.
   *
   * @return size_t the size of the iterator work queue.
   */
  size_t ImageTraversal::Iterator::size() const {
    return work_list_.size();
  }

  /**
   * Iterator empty function.
   *
   * @return bool whether the iterator work queue is empty.
   */
  bool ImageTraversal::Iterator::empty() const {
    return work_list_.empty();
  }

}