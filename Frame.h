//
// Created by ilija on 2.9.2025..
//

#ifndef PROJEKAT_FRAME_H
#define PROJEKAT_FRAME_H
#include <opencv2/core/mat.hpp>
class Frame {
private:
    cv::Mat image;
public:
    Frame() = default;
    explicit Frame(cv::Mat image) : image(image) {}

    cv::Mat getImage() const{return image;}

    void setImage(cv::Mat image){this->image = image;}
};
#endif //PROJEKAT_FRAME_H