//
// Created by ilija on 2.9.2025..
//

#ifndef PROJEKAT_GREYSCALERENDERER_H
#define PROJEKAT_GREYSCALERENDERER_H
#include "Renderer.h"

class GreyscaleRenderer : public Renderer {
private:
    std::string asciiChars = " .'`^\",:;Il!i~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
public:
    cv::Mat renderFrame (const Frame& frame, int chunkSize) const override {
        cv::Mat grey;
        cv::cvtColor(frame.getImage(), grey, cv::COLOR_BGR2GRAY);

        if (!isValidChunkSize(grey, chunkSize)) {
            throw std::runtime_error(
                "Chunk size " + std::to_string(chunkSize) +
                " does not evenly divide image dimensions " +
                std::to_string(grey.cols) + "x" + std::to_string(grey.rows)
            );
        }

        int rows = grey.rows;
        int cols = grey.cols;

        cv::Mat rendered(rows,cols,CV_8UC3,cv::Scalar(0,0,0));
        for (int y = 0; y < rows; y+= chunkSize) {
            for (int x = 0; x < cols; x+= chunkSize) {
                cv::Rect chunkRect(x, y, chunkSize, chunkSize);
                cv::Mat chunk = grey(chunkRect);

                double averageBrightness = cv::mean(chunk)[0];
                int idx = static_cast<int>((averageBrightness/255.0)*(asciiChars.length()-1));
                char asciiChar = asciiChars[idx];

                cv::putText(rendered, std::string(1,asciiChar), cv::Point(x,y+chunkSize),cv::FONT_HERSHEY_PLAIN,chunkSize/8.0,cv::Scalar(255,255,255),1,cv::LINE_AA);
            }
        }
        return rendered;
    }
};
#endif //PROJEKAT_GREYSCALERENDERER_H