/**
 * @file test_bytetracker.cpp
 * @brief ByteTracker 模块单元测试
 * @details 测试多目标跟踪功能
 * @date 2025-11-05
 */

#include <iostream>
#include <vector>
#include <cassert>
#include <opencv2/core.hpp>
#include "../inc/tracker/ByteTracker.hpp"
#include "../inc/config/Config.h"

void test_initialization() {
    std::cout << "Test: ByteTracker Initialization...";
    
    // 创建ByteTracker实例
    ByteTracker tracker(0.5f, 0.6f, 0.8f, 30);
    
    // 检查初始状态
    auto stracks = tracker.get_tracked_stracks();
    assert(stracks.empty() && "Initial tracked list should be empty");
    
    std::cout << " PASSED" << std::endl;
}

void test_single_target_tracking() {
    std::cout << "Test: Single Target Tracking...";
    
    ByteTracker tracker(0.5f, 0.6f, 0.8f, 30);
    
    // 创建测试检测结果
    std::vector<result> detections;
    result det;
    det.class_id = R1;
    det.conf = 0.9f;
    det.bbox = cv::Rect2f(100, 100, 50, 50);
    det.kpoints = {
        cv::Point2f(100, 100),
        cv::Point2f(100, 150),
        cv::Point2f(150, 150),
        cv::Point2f(150, 100)
    };
    detections.push_back(det);
    
    // 第一帧：新目标
    auto stracks = tracker.update(detections);
    assert(stracks.size() == 1 && "Should have 1 tracked target");
    assert(stracks[0]->state == TrackState::Tracked && "Target should be tracked");
    assert(stracks[0]->track_id >= 0 && "Track ID should be valid");
    
    int first_id = stracks[0]->track_id;
    
    // 第二帧：相同位置
    stracks = tracker.update(detections);
    assert(stracks.size() == 1 && "Should still have 1 tracked target");
    assert(stracks[0]->track_id == first_id && "Track ID should persist");
    
    std::cout << " PASSED" << std::endl;
}

void test_multiple_targets() {
    std::cout << "Test: Multiple Targets Tracking...";
    
    ByteTracker tracker(0.5f, 0.6f, 0.8f, 30);
    
    // 创建3个目标
    std::vector<result> detections;
    for (int i = 0; i < 3; i++) {
        result det;
        det.class_id = static_cast<armo_classes>(R1 + i);
        det.conf = 0.9f;
        det.bbox = cv::Rect2f(100 + i * 100, 100, 50, 50);
        det.kpoints = {
            cv::Point2f(100 + i * 100, 100),
            cv::Point2f(100 + i * 100, 150),
            cv::Point2f(150 + i * 100, 150),
            cv::Point2f(150 + i * 100, 100)
        };
        detections.push_back(det);
    }
    
    auto stracks = tracker.update(detections);
    assert(stracks.size() == 3 && "Should have 3 tracked targets");
    
    // 验证每个目标都有唯一ID
    std::set<int> ids;
    for (const auto& track : stracks) {
        ids.insert(track->track_id);
    }
    assert(ids.size() == 3 && "All targets should have unique IDs");
    
    std::cout << " PASSED" << std::endl;
}

void test_target_lost_recovery() {
    std::cout << "Test: Target Lost and Recovery...";
    
    ByteTracker tracker(0.5f, 0.6f, 0.8f, 5);  // max_time_lost = 5
    
    // 第1帧：1个目标
    std::vector<result> detections1;
    result det;
    det.class_id = R1;
    det.conf = 0.9f;
    det.bbox = cv::Rect2f(100, 100, 50, 50);
    det.kpoints = {
        cv::Point2f(100, 100),
        cv::Point2f(100, 150),
        cv::Point2f(150, 150),
        cv::Point2f(150, 100)
    };
    detections1.push_back(det);
    
    auto stracks1 = tracker.update(detections1);
    assert(stracks1.size() == 1);
    int original_id = stracks1[0]->track_id;
    
    // 第2-4帧：目标消失
    std::vector<result> empty_detections;
    for (int i = 0; i < 3; i++) {
        tracker.update(empty_detections);
    }
    
    // 第5帧：目标重新出现（相同位置）
    auto stracks2 = tracker.update(detections1);
    
    // 验证目标恢复（ID可能相同或不同，取决于实现）
    assert(!stracks2.empty() && "Target should be recovered or re-detected");
    
    std::cout << " PASSED" << std::endl;
}

void test_iou_matching() {
    std::cout << "Test: IOU Matching Logic...";
    
    ByteTracker tracker(0.5f, 0.6f, 0.8f, 30);
    
    // 第1帧
    std::vector<result> detections1;
    result det1;
    det1.class_id = R1;
    det1.conf = 0.9f;
    det1.bbox = cv::Rect2f(100, 100, 50, 50);
    det1.kpoints = {cv::Point2f(100, 100), cv::Point2f(100, 150), 
                    cv::Point2f(150, 150), cv::Point2f(150, 100)};
    detections1.push_back(det1);
    
    auto stracks1 = tracker.update(detections1);
    int id1 = stracks1[0]->track_id;
    
    // 第2帧：目标轻微移动（高IOU）
    std::vector<result> detections2;
    result det2;
    det2.class_id = R1;
    det2.conf = 0.9f;
    det2.bbox = cv::Rect2f(105, 105, 50, 50);  // 移动5像素
    det2.kpoints = {cv::Point2f(105, 105), cv::Point2f(105, 155),
                    cv::Point2f(155, 155), cv::Point2f(155, 105)};
    detections2.push_back(det2);
    
    auto stracks2 = tracker.update(detections2);
    assert(stracks2[0]->track_id == id1 && "ID should persist for high IOU match");
    
    std::cout << " PASSED" << std::endl;
}

int main() {
    std::cout << "\n========== ByteTracker Unit Tests ==========" << std::endl;
    
    try {
        test_initialization();
        test_single_target_tracking();
        test_multiple_targets();
        test_target_lost_recovery();
        test_iou_matching();
        
        std::cout << "\n============ All Tests PASSED! =============" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\nTest FAILED with exception: " << e.what() << std::endl;
        return 1;
    }
}



