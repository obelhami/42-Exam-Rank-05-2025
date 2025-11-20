
#include "vect2.hpp"
#include <iostream>
#include <cassert>
#include <sstream>

// Helper function to compare floating point values
bool isEqual(double a, double b, double epsilon = 0.0001) {
    return std::abs(a - b) < epsilon;
}

void testConstructors() {
    std::cout << "\n=== TESTING CONSTRUCTORS ===" << std::endl;
    
    vect2 v1;
    std::cout << "Default constructor: " << v1 << " (expected: {0, 0})" << std::endl;
    assert(v1[0] == 0 && v1[1] == 0);
    
    vect2 v2(5, 10);
    std::cout << "Parameterized constructor: " << v2 << " (expected: {5, 10})" << std::endl;
    assert(v2[0] == 5 && v2[1] == 10);
    
    vect2 v3(v2);
    std::cout << "Copy constructor: " << v3 << " (expected: {5, 10})" << std::endl;
    assert(v3[0] == 5 && v3[1] == 10);
    
    vect2 v4 = v2;
    std::cout << "Copy assignment: " << v4 << " (expected: {5, 10})" << std::endl;
    assert(v4[0] == 5 && v4[1] == 10);
    
    std::cout << "✓ All constructor tests passed!\n" << std::endl;
}

void testArithmetic() {
    std::cout << "\n=== TESTING ARITHMETIC OPERATORS ===" << std::endl;
    
    vect2 v1(3, 4);
    vect2 v2(1, 2);
    
    vect2 v3 = v1 + v2;
    std::cout << v1 << " + " << v2 << " = " << v3 << " (expected: {4, 6})" << std::endl;
    assert(v3[0] == 4 && v3[1] == 6);
    
    vect2 v4 = v1 - v2;
    std::cout << v1 << " - " << v2 << " = " << v4 << " (expected: {2, 2})" << std::endl;
    assert(v4[0] == 2 && v4[1] == 2);
    
    vect2 v5 = v1 * 2;
    std::cout << v1 << " * 2 = " << v5 << " (expected: {6, 8})" << std::endl;
    assert(v5[0] == 6 && v5[1] == 8);
    
    vect2 v6 = 3 * v2;
    std::cout << "3 * " << v2 << " = " << v6 << " (expected: {3, 6})" << std::endl;
    assert(v6[0] == 3 && v6[1] == 6);
    
    vect2 v7 = v1 * v2;
    std::cout << v1 << " * " << v2 << " = " << v7 << " (expected: {3, 8})" << std::endl;
    assert(v7[0] == 3 && v7[1] == 8);
    
    vect2 v8 = -v1;
    std::cout << "-" << v1 << " = " << v8 << " (expected: {-3, -4})" << std::endl;
    assert(v8[0] == -3 && v8[1] == -4);
    
    std::cout << "✓ All arithmetic tests passed!\n" << std::endl;
}

void testCompoundAssignment() {
    std::cout << "\n=== TESTING COMPOUND ASSIGNMENT OPERATORS ===" << std::endl;
    
    vect2 v1(10, 20);
    vect2 v2(5, 3);
    
    std::cout << "Initial: v1 = " << v1 << std::endl;
    v1 += v2;
    std::cout << "After v1 += " << v2 << ": v1 = " << v1 << " (expected: {15, 23})" << std::endl;
    assert(v1[0] == 15 && v1[1] == 23);
    
    v1 -= v2;
    std::cout << "After v1 -= " << v2 << ": v1 = " << v1 << " (expected: {10, 20})" << std::endl;
    assert(v1[0] == 10 && v1[1] == 20);
    
    v1 *= 2;
    std::cout << "After v1 *= 2: v1 = " << v1 << " (expected: {20, 40})" << std::endl;
    assert(v1[0] == 20 && v1[1] == 40);
    
    // Test chaining
    vect2 v3(1, 1);
    vect2 v4(2, 2);
    v3 += v4 += vect2(3, 3);
    std::cout << "Chained v3 += v4 += {3, 3}: v3 = " << v3 << ", v4 = " << v4 << std::endl;
    std::cout << "(expected: v3 = {6, 6}, v4 = {5, 5})" << std::endl;
    assert(v3[0] == 6 && v3[1] == 6);
    assert(v4[0] == 5 && v4[1] == 5);
    
    std::cout << "✓ All compound assignment tests passed!\n" << std::endl;
}

void testIncrementDecrement() {
    std::cout << "\n=== TESTING INCREMENT/DECREMENT OPERATORS ===" << std::endl;
    
    vect2 v1(5, 10);
    std::cout << "Initial: v1 = " << v1 << std::endl;
    
    vect2 v2 = v1++;
    std::cout << "v2 = v1++: v2 = " << v2 << ", v1 = " << v1 << std::endl;
    std::cout << "(expected: v2 = {5, 10}, v1 = {6, 11})" << std::endl;
    assert(v2[0] == 5 && v2[1] == 10);
    assert(v1[0] == 6 && v1[1] == 11);
    
    vect2 v3 = ++v1;
    std::cout << "v3 = ++v1: v3 = " << v3 << ", v1 = " << v1 << std::endl;
    std::cout << "(expected: v3 = {7, 12}, v1 = {7, 12})" << std::endl;
    assert(v3[0] == 7 && v3[1] == 12);
    assert(v1[0] == 7 && v1[1] == 12);
    
    vect2 v4 = v1--;
    std::cout << "v4 = v1--: v4 = " << v4 << ", v1 = " << v1 << std::endl;
    std::cout << "(expected: v4 = {7, 12}, v1 = {6, 11})" << std::endl;
    assert(v4[0] == 7 && v4[1] == 12);
    assert(v1[0] == 6 && v1[1] == 11);
    
    vect2 v5 = --v1;
    std::cout << "v5 = --v1: v5 = " << v5 << ", v1 = " << v1 << std::endl;
    std::cout << "(expected: v5 = {5, 10}, v1 = {5, 10})" << std::endl;
    assert(v5[0] == 5 && v5[1] == 10);
    assert(v1[0] == 5 && v1[1] == 10);
    
    std::cout << "✓ All increment/decrement tests passed!\n" << std::endl;
}

void testComparison() {
    std::cout << "\n=== TESTING COMPARISON OPERATORS ===" << std::endl;
    
    vect2 v1(3, 4);
    vect2 v2(3, 4);
    vect2 v3(5, 6);
    
    std::cout << v1 << " == " << v2 << ": " << (v1 == v2) << " (expected: 1)" << std::endl;
    assert(v1 == v2);
    
    std::cout << v1 << " == " << v3 << ": " << (v1 == v3) << " (expected: 0)" << std::endl;
    assert(!(v1 == v3));
    
    std::cout << v1 << " != " << v3 << ": " << (v1 != v3) << " (expected: 1)" << std::endl;
    assert(v1 != v3);
    
    std::cout << v1 << " != " << v2 << ": " << (v1 != v2) << " (expected: 0)" << std::endl;
    assert(!(v1 != v2));
    
    std::cout << "✓ All comparison tests passed!\n" << std::endl;
}

void testSubscript() {
    std::cout << "\n=== TESTING SUBSCRIPT OPERATOR ===" << std::endl;
    
    vect2 v1(7, 9);
    std::cout << "v1 = " << v1 << std::endl;
    std::cout << "v1[0] = " << v1[0] << " (expected: 7)" << std::endl;
    std::cout << "v1[1] = " << v1[1] << " (expected: 9)" << std::endl;
    assert(v1[0] == 7 && v1[1] == 9);
    
    v1[0] = 100;
    v1[1] = 200;
    std::cout << "After v1[0] = 100, v1[1] = 200: v1 = " << v1 << " (expected: {100, 200})" << std::endl;
    assert(v1[0] == 100 && v1[1] == 200);
    
    const vect2 v2(42, 84);
    std::cout << "const v2 = " << v2 << std::endl;
    std::cout << "v2[0] = " << v2[0] << ", v2[1] = " << v2[1] << " (expected: 42, 84)" << std::endl;
    assert(v2[0] == 42 && v2[1] == 84);
    
    std::cout << "✓ All subscript tests passed!\n" << std::endl;
}

void testComplexExpressions() {
    std::cout << "\n=== TESTING COMPLEX EXPRESSIONS ===" << std::endl;
    
    vect2 v1(2, 3);
    vect2 v2(4, 5);
    vect2 v3(1, 1);
    
    vect2 result1 = v1 + v2 * 2 - v3;
    std::cout << v1 << " + " << v2 << " * 2 - " << v3 << " = " << result1 << std::endl;
    std::cout << "(expected: {9, 12})" << std::endl;
    assert(result1[0] == 9 && result1[1] == 12);
    
    vect2 result2 = (v1 + v2) * (v3 + v3);
    std::cout << "(" << v1 << " + " << v2 << ") * (" << v3 << " + " << v3 << ") = " << result2 << std::endl;
    std::cout << "(expected: {12, 16})" << std::endl;
    assert(result2[0] == 12 && result2[1] == 16);
    
    vect2 result3 = -(-v1 + v2) - v3 * 3;
    std::cout << "-(-" << v1 << " + " << v2 << ") - " << v3 << " * 3 = " << result3 << std::endl;
    std::cout << "(expected: {-1, -1})" << std::endl;
    assert(result3[0] == -1 && result3[1] == -1);
    
    vect2 v4(10, 20);
    v4 = v4 + v4 - v4;
    std::cout << "v4 = v4 + v4 - v4: v4 = " << v4 << " (expected: {10, 20})" << std::endl;
    assert(v4[0] == 10 && v4[1] == 20);
    
    vect2 v5(5, 5);
    v5 = (v5 += v3) += v3;
    std::cout << "v5 = (v5 += " << v3 << ") += " << v3 << ": v5 = " << v5 << " (expected: {7, 7})" << std::endl;
    assert(v5[0] == 7 && v5[1] == 7);
    
    std::cout << "✓ All complex expression tests passed!\n" << std::endl;
}

void testEdgeCases() {
    std::cout << "\n=== TESTING EDGE CASES ===" << std::endl;
    
    vect2 v1(0, 0);
    vect2 v2(0, 0);
    std::cout << "Zero vectors equal: " << v1 << " == " << v2 << ": " << (v1 == v2) << " (expected: 1)" << std::endl;
    assert(v1 == v2);
    
    vect2 v3(-5, -10);
    vect2 v4 = -v3;
    std::cout << "Negation of negative: -" << v3 << " = " << v4 << " (expected: {5, 10})" << std::endl;
    assert(v4[0] == 5 && v4[1] == 10);
    
    vect2 v5(100, 200);
    v5 *= 0;
    std::cout << "Multiply by zero: v5 *= 0: v5 = " << v5 << " (expected: {0, 0})" << std::endl;
    assert(v5[0] == 0 && v5[1] == 0);
    
    vect2 v6(1, 1);
    for (int i = 0; i < 5; i++) {
        ++v6;
    }
    std::cout << "Multiple increments (5x): v6 = " << v6 << " (expected: {6, 6})" << std::endl;
    assert(v6[0] == 6 && v6[1] == 6);
    
    vect2 v7(3.5, 7.25);
    std::cout << "Floating point vector: " << v7 << " (expected: {3.5, 7.25})" << std::endl;
    assert(isEqual(v7[0], 3.5) && isEqual(v7[1], 7.25));
    
    std::cout << "✓ All edge case tests passed!\n" << std::endl;
}

void testStreamOperator() {
    std::cout << "\n=== TESTING STREAM OPERATOR ===" << std::endl;
    
    vect2 v1(42, 84);
    std::ostringstream oss;
    oss << v1;
    std::string output = oss.str();
    std::cout << "Stream output: " << output << " (expected: {42, 84})" << std::endl;
    assert(output == "{42, 84}");
    
    std::cout << "✓ Stream operator test passed!\n" << std::endl;
}

void stressTest() {
    std::cout << "\n=== STRESS TEST ===" << std::endl;
    
    vect2 v(1, 1);
    for (int i = 0; i < 1000; i++) {
        v += vect2(1, 1);
    }
    std::cout << "After 1000 additions of {1, 1}: " << v << " (expected: {1001, 1001})" << std::endl;
    assert(v[0] == 1001 && v[1] == 1001);
    
    vect2 v2(2, 2);
    for (int i = 0; i < 10; i++) {
        v2 *= 2;
    }
    std::cout << "After 10 multiplications by 2: " << v2 << " (expected: {2048, 2048})" << std::endl;
    assert(v2[0] == 2048 && v2[1] == 2048);
    
    std::cout << "✓ Stress test passed!\n" << std::endl;
}

int main() {
    std::cout << "╔════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║     COMPREHENSIVE vect2 CLASS TEST SUITE              ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════╝" << std::endl;
    
    try {
        testConstructors();
        testArithmetic();
        testCompoundAssignment();
        testIncrementDecrement();
        testComparison();
        testSubscript();
        testComplexExpressions();
        testEdgeCases();
        testStreamOperator();
        stressTest();
        
        std::cout << "\n╔════════════════════════════════════════════════════════╗" << std::endl;
        std::cout << "║  ✓✓✓ ALL TESTS PASSED SUCCESSFULLY! ✓✓✓              ║" << std::endl;
        std::cout << "║  Your vect2 implementation is working perfectly!      ║" << std::endl;
        std::cout << "╚════════════════════════════════════════════════════════╝" << std::endl;
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n✗ TEST FAILED: " << e.what() << std::endl;
        return 1;
    }
}