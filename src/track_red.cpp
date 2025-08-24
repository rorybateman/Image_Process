#include <ros/ros.h>
#include <geometry_msgs/Point.h> // For x,y,z position
#include <opencv2/opencv.hpp>
#include <iostream>


// Create the ROS message
geometry_msgs::Point agent_pos;

ros::init(argc, argv, "color_tracker");
ros::NodeHandle nh;

ros::Publisher agent_pos_pub = nh.advertise<geometry_msgs::Point>("agent_position", 10);


int main() {
    // STEP 1: Open camera
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Error: Could not open camera\n";
        return -1;
    }

    cv::Mat frame, mask, result;

    // Define BGR filter range (based on your sample values)
    //cv::Scalar lower_bgr(185, 180, 230); // min Blue, Green, Red
    //cv::Scalar upper_bgr(210, 195, 255); // max Blue, Green, Red

    //cv::Scalar lower_bgr(180, 180, 225); // min Blue, Green, Red
    //cv::Scalar upper_bgr(215, 200, 255); // max Blue, Green, Red

    cv::Scalar lower_bgr(170, 170, 215); // min Blue, Green, Red
    cv::Scalar upper_bgr(225, 210, 255); // max Blue, Green, Red


    while (true) {
        // STEP 2: Grab a frame
        cap >> frame;
        if (frame.empty()) {
            std::cerr << "Error: empty frame\n";
            break;
        }

        // STEP 3: Apply mask
        cv::inRange(frame, lower_bgr, upper_bgr, mask);
        
        cv::Moments m = cv::moments(mask, true); // compute moments from mask
        if (m.m00 != 0) {
            int cx = int(m.m10 / m.m00);  // x-coordinate of centroid
            int cy = int(m.m01 / m.m00);  // y-coordinate of centroid
            // Draw a circle on the result
            cv::circle(result, cv::Point(cx, cy), 5, cv::Scalar(0, 0, 255), -1);
        }
        // Normalize pixel coordinates (optional)
        agent_pos.x = static_cast<double>(cx) / frame.cols; // 0.0 - 1.0
        agent_pos.y = static_cast<double>(cy) / frame.rows; // 0.0 - 1.0
        agent_pos.z = 0.0; // you can leave z=0 for 2D tracking

        agent_pos_pub.publish(agent_pos);
        ros::spinOnce();

        // STEP 4: Apply mask to original frame
        cv::bitwise_and(frame, frame, result, mask);

        // STEP 5: Show results
        cv::imshow("Original", frame);
        cv::imshow("Mask", mask);
        cv::imshow("Masked Image", result);

        // Quit on ESC or 'q'
        int key = cv::waitKey(30);
        if (key == 27 || key == 'q') break;
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
