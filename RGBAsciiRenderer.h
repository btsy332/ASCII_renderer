//
// Created by ilija on 2.9.2025..
//

#ifndef PROJEKAT_RGBASCIIRENDERER_H
#define PROJEKAT_RGBASCIIRENDERER_H
#include "Renderer.h"

class RGBAsciiRenderer : public Renderer {
private:
    std::string asciiChars = " .'`^\",:;Il!i~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
public:
    cv::Mat renderFrame(const Frame& frame, int chunkSize) const override {
        const cv::Mat& image = frame.getImage();
        int rows = image.rows;
        int cols = image.cols;

        cv::Mat rendered(rows, cols, CV_8UC3, cv::Scalar(0,0,0));

        if (!isValidChunkSize(image, chunkSize)) {
            throw std::runtime_error(
                "Chunk size " + std::to_string(chunkSize) +
                " does not evenly divide image dimensions " +
                std::to_string(image.cols) + "x" + std::to_string(image.rows)
            );
        }

        for (int y = 0; y < rows; y += chunkSize) {
            for (int x = 0; x < cols; x += chunkSize) {
                cv::Rect chunkRect(x, y, chunkSize, chunkSize);
                cv::Mat chunk = image(chunkRect);

                // Compute average color
                cv::Scalar avgColor = cv::mean(chunk);

                // Compute brightness for selecting ASCII char
                double brightness = (0.2126*avgColor[2] + 0.7152*avgColor[1] + 0.0722*avgColor[0]); // Luminance formula
                int idx = static_cast<int>(brightness / 255.0 * (asciiChars.size() - 1));
                char asciiChar = asciiChars[idx];

                // Draw character in average color
                cv::putText(rendered, std::string(1, asciiChar), cv::Point(x, y + chunkSize),
                            cv::FONT_HERSHEY_PLAIN, chunkSize / 8.0,
                            cv::Scalar(avgColor[0], avgColor[1], avgColor[2]),
                            1, cv::LINE_AA);
            }
        }
        return rendered;
    }
};
#endif //PROJEKAT_RGBASCIIRENDERER_H