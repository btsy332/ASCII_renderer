#include <iostream>
#include "Video.h"
#include "GreyscaleRenderer.h"
#include "RGBAsciiRenderer.h"
#include <opencv2/opencv.hpp>

int main(int argc, char* argv[]) {
    if (argc != 5) {
        std::cerr << "Usage: " << argv[0]
                  << " <input_video> <chunk_size> <renderer> <output_video>\n";
        return 1;
    }

    std::string inputPath = argv[1];
    int chunkSize = std::stoi(argv[2]);
    std::string rendererType = argv[3];
    std::string outputPath = argv[4];

    // Load the video
    Video video = Video::loadVideo(inputPath);
    if (video.getFrameCount() == 0) {
        std::cerr << "Failed to load video.\n";
        return 1;
    }

    // Create the renderer
    std::unique_ptr<Renderer> renderer;
    if (rendererType == "greyscale") {
        renderer = std::make_unique<GreyscaleRenderer>();
    } else if (rendererType == "rgb") {
        renderer = std::make_unique<RGBAsciiRenderer>();
    } else {
        std::cerr << "Unknown renderer type: " << rendererType << "\n";
        return 1;
    }

    // Prepare VideoWriter
    cv::VideoWriter writer;
    int codec = cv::VideoWriter::fourcc('m','p','4','v'); // mp4
    writer.open(outputPath, codec, video.getFps(),
                cv::Size(video.getWidth(), video.getHeight()));

    if (!writer.isOpened()) {
        std::cerr << "Failed to open output video for writing.\n";
        return 1;
    }

    // Render frames
    for (size_t i = 0; i < video.getFrameCount(); ++i) {
        cv::Mat rendered = renderer->renderFrame(video.getFrame(i), chunkSize);
        writer.write(rendered);
        std::cout << "\rProcessing frame " << i+1 << "/" << video.getFrameCount() << std::flush;
    }

    std::cout << "\nDone! Output saved to " << outputPath << "\n";
    return 0;
}