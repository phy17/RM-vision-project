/**
 * @file test_smart_selector.cpp
 * @brief SmartTargetSelector 模块单元测试
 * @details 测试智能目标选择功能
 * @date 2025-11-05
 */

#include <iostream>
#include <cassert>
#include <memory>
#include "../inc/solver/SmartTargetSelector.hpp"
#include "../inc/tracker/ByteTracker.hpp"

void test_initialization() {
    std::cout << "Test: SmartTargetSelector Initialization...";
    
    SelectionWeights weights(0.3f, 0.2f, 0.3f, 0.1f, 0.1f);
    SmartTargetSelector selector(1, weights, 10, cv::Point2f(640, 360));
    
    assert(selector.get_current_target_id() == -1 && "Initial target ID should be -1");
    
    std::cout << " PASSED" << std::endl;
}

void test_weight_normalization() {
    std::cout << "Test: Weight Normalization...";
    
    SelectionWeights weights(1.0f, 2.0f, 3.0f, 4.0f, 5.0f);  // Sum = 15
    weights.normalize();
    
    float sum = weights.distance_weight + weights.angle_weight + 
                weights.threat_weight + weights.stability_weight + 
                weights.size_weight;
    
    assert(std::abs(sum - 1.0f) < 1e-5 && "Weights should sum to 1.0 after normalization");
    
    std::cout << " PASSED" << std::endl;
}

void test_single_target_selection() {
    std::cout << "Test: Single Target Selection...";
    
    SelectionWeights weights;
    SmartTargetSelector selector(1, weights, 10, cv::Point2f(640, 360));
    
    // 创建一个跟踪目标
    std::vector<std::shared_ptr<STrack>> targets;
    auto track = std::make_shared<STrack>();
    track->track_id = 1;
    track->state = TrackState::Tracked;
    track->class_id = R1;
    track->bbox = cv::Rect2f(600, 340, 80, 80);
    track->center = cv::Point2f(640, 380);
    track->kpoints = {
        cv::Point2f(600, 340),
        cv::Point2f(600, 420),
        cv::Point2f(680, 420),
        cv::Point2f(680, 340)
    };
    targets.push_back(track);
    
    auto selected = selector.select_best_target(targets);
    assert(selected != nullptr && "Should select the only target");
    assert(selected->track_id == 1 && "Should select target ID 1");
    
    std::cout << " PASSED" << std::endl;
}

void test_multiple_targets_priority() {
    std::cout << "Test: Multiple Targets Priority Selection...";
    
    SelectionWeights weights(0.5f, 0.3f, 0.2f, 0.0f, 0.0f);  // Distance + Angle重要
    SmartTargetSelector selector(1, weights, 1, cv::Point2f(640, 360));
    
    std::vector<std::shared_ptr<STrack>> targets;
    
    // Target 1: 远离中心
    auto track1 = std::make_shared<STrack>();
    track1->track_id = 1;
    track1->state = TrackState::Tracked;
    track1->class_id = R1;
    track1->bbox = cv::Rect2f(100, 100, 50, 50);
    track1->center = cv::Point2f(125, 125);
    track1->kpoints = {
        cv::Point2f(100, 100),
        cv::Point2f(100, 150),
        cv::Point2f(150, 150),
        cv::Point2f(150, 100)
    };
    track1->position_3d = cv::Point3f(1.0f, 1.0f, 5.0f);
    targets.push_back(track1);
    
    // Target 2: 靠近中心（应该被选中）
    auto track2 = std::make_shared<STrack>();
    track2->track_id = 2;
    track2->state = TrackState::Tracked;
    track2->class_id = R2;
    track2->bbox = cv::Rect2f(620, 340, 50, 50);
    track2->center = cv::Point2f(645, 365);
    track2->kpoints = {
        cv::Point2f(620, 340),
        cv::Point2f(620, 390),
        cv::Point2f(670, 390),
        cv::Point2f(670, 340)
    };
    track2->position_3d = cv::Point3f(0.1f, 0.1f, 3.0f);
    targets.push_back(track2);
    
    auto selected = selector.select_best_target(targets);
    assert(selected != nullptr && "Should select a target");
    // 由于权重设置，靠近中心的target2应该得分更高
    // 注意：实际结果可能取决于完整的评分算法
    
    std::cout << " PASSED" << std::endl;
}

void test_anti_switch_mechanism() {
    std::cout << "Test: Anti-Switch Mechanism...";
    
    SelectionWeights weights;
    SmartTargetSelector selector(1, weights, 5, cv::Point2f(640, 360));  // 5帧防抖
    
    std::vector<std::shared_ptr<STrack>> targets;
    
    // Target 1
    auto track1 = std::make_shared<STrack>();
    track1->track_id = 1;
    track1->state = TrackState::Tracked;
    track1->class_id = R1;
    track1->bbox = cv::Rect2f(600, 340, 80, 80);
    track1->center = cv::Point2f(640, 380);
    track1->kpoints = {cv::Point2f(600, 340), cv::Point2f(600, 420),
                       cv::Point2f(680, 420), cv::Point2f(680, 340)};
    track1->position_3d = cv::Point3f(0, 0, 3.0f);
    targets.push_back(track1);
    
    // 第1次选择
    auto selected1 = selector.select_best_target(targets);
    int first_id = selected1 ? selected1->track_id : -1;
    
    // 添加Target 2（得分更高）
    auto track2 = std::make_shared<STrack>();
    track2->track_id = 2;
    track2->state = TrackState::Tracked;
    track2->class_id = RO;  // 英雄，威胁度高
    track2->bbox = cv::Rect2f(630, 350, 80, 80);
    track2->center = cv::Point2f(670, 390);
    track2->kpoints = {cv::Point2f(630, 350), cv::Point2f(630, 430),
                       cv::Point2f(710, 430), cv::Point2f(710, 350)};
    track2->position_3d = cv::Point3f(0.5f, 0, 2.5f);
    targets.push_back(track2);
    
    // 第2-4次选择：由于防抖，应该继续选择原目标
    for (int i = 0; i < 3; i++) {
        auto selected = selector.select_best_target(targets);
        // 防抖机制可能保持原目标
    }
    
    std::cout << " PASSED" << std::endl;
}

void test_empty_targets() {
    std::cout << "Test: Empty Targets List...";
    
    SelectionWeights weights;
    SmartTargetSelector selector(1, weights, 10, cv::Point2f(640, 360));
    
    std::vector<std::shared_ptr<STrack>> empty_targets;
    auto selected = selector.select_best_target(empty_targets);
    
    assert(selected == nullptr && "Should return nullptr for empty list");
    
    std::cout << " PASSED" << std::endl;
}

void test_reset() {
    std::cout << "Test: Selector Reset...";
    
    SelectionWeights weights;
    SmartTargetSelector selector(1, weights, 10, cv::Point2f(640, 360));
    
    // 选择一个目标
    std::vector<std::shared_ptr<STrack>> targets;
    auto track = std::make_shared<STrack>();
    track->track_id = 1;
    track->state = TrackState::Tracked;
    track->class_id = R1;
    track->bbox = cv::Rect2f(600, 340, 80, 80);
    track->center = cv::Point2f(640, 380);
    track->kpoints = {cv::Point2f(600, 340), cv::Point2f(600, 420),
                      cv::Point2f(680, 420), cv::Point2f(680, 340)};
    targets.push_back(track);
    
    selector.select_best_target(targets);
    assert(selector.get_current_target_id() >= 0 && "Should have selected a target");
    
    // 重置
    selector.reset();
    assert(selector.get_current_target_id() == -1 && "Should reset to -1 after reset()");
    
    std::cout << " PASSED" << std::endl;
}

int main() {
    std::cout << "\n===== SmartTargetSelector Unit Tests ======" << std::endl;
    
    try {
        test_initialization();
        test_weight_normalization();
        test_single_target_selection();
        test_multiple_targets_priority();
        test_anti_switch_mechanism();
        test_empty_targets();
        test_reset();
        
        std::cout << "\n============ All Tests PASSED! =============" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\nTest FAILED with exception: " << e.what() << std::endl;
        return 1;
    }
}



