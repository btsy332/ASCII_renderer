//
// Created by ilija on 2.9.2025..
//

#ifndef PROJEKAT_RENDERER_H
#define PROJEKAT_RENDERER_H
#include "Video.h"

class Renderer {
public:
    virtual ~Renderer() = default;

    virtual cv::Mat renderFrame (const Frame& frame, int chunkSize) const = 0;

    std::vector<cv::Mat> renderVideo(const Video& video, int chunkSize) const {
        std::vector<cv::Mat> renderedFrames;
        for (size_t i = 0; i < video.getFrameCount(); i++) {
            renderedFrames.push_back(renderFrame(video.getFrame(i), chunkSize));
        }
        return renderedFrames;
    }
protected:
    bool isValidChunkSize(const cv::Mat& image, int chunkSize) const {
        return image.cols % chunkSize == 0 && image.rows % chunkSize == 0;
    }
};
#endif //PROJEKAT_RENDERER_H