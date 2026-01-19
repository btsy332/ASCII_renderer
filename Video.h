//
// Created by ilija on 2.9.2025..
//

#ifndef PROJEKAT_VIDEO_H
#define PROJEKAT_VIDEO_H
#include "Frame.h"
#include <vector>
#include <opencv2/videoio/videoio.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/calib3d/calib3d.hpp>
#include <iostream>
class Video {
private:
    std::vector<Frame> frames;
    int width, height;
    double fps;
    int channels;
public:
    Video() = default;
    static Video loadVideo(const std::string& filename) {
        Video v;
        cv::VideoCapture cap(filename);
        if (!cap.isOpened()) {
            std::cout << "Can't open file " << filename << std::endl;
            return {};
        }
        v.width = cap.get(cv::CAP_PROP_FRAME_WIDTH);
        v.height = cap.get(cv::CAP_PROP_FRAME_HEIGHT);
        v.fps = cap.get(cv::CAP_PROP_FPS);
        v.channels = cap.get(cv::CAP_PROP_VIDEO_TOTAL_CHANNELS);

        cv::Mat frame;
        if (cap.read(frame)) {
            v.channels = frame.channels();
            v.frames.push_back(Frame(frame.clone()));
            while (cap.read(frame)) {
                v.frames.push_back(Frame(frame.clone()));
            }
        }
        return v;
    }
    int getWidth() const {return width;}
    int getHeight() const {return height;}
    double getFps() const {return fps;}
    int getChannels() const {return channels;}
    size_t getFrameCount() const {return frames.size();}
    const Frame& getFrame(size_t index) const {return frames[index];}

    void play() const {
        if (frames.empty()) return;
        cv::namedWindow("Video Playback", cv::WINDOW_AUTOSIZE);
        int delay = static_cast<int>(1000 / fps);

        for (const auto& f : frames) {
            cv::imshow("Video Playback", f.getImage());
            if (cv::waitKey(delay) == 27) break; // Press ESC to stop
        }

        cv::destroyWindow("Video Playback");
    }

    void convertToGrayscale() {
        for (Frame& f : frames) {
            cv::Mat gray;
            cv::cvtColor(f.getImage(), gray, cv::COLOR_BGR2GRAY);
            f.setImage(gray);
        }
        channels = 1; // Grayscale has 1 channel
    }

};
#endif //PROJEKAT_VIDEO_H