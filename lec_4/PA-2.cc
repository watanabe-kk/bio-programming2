#include"image.hpp"
#include<iostream>
using namespace std;


int main() {
    string input_path = "grey.jpg"; 
    string output_path = "otsu_result.png";

    Image img(input_path);

    int width = img.w;
    int height = img.h;
    int channels = img.ch;

    vector<int> gray(width * height, 0);
    vector<int> hist(256, 0);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int val = 0;
            if (channels == 1) {
                val = static_cast<int>(img.GetPixel(y, x, 0));
            }

            if (val < 0) val = 0;
            if (val > 255) val = 255;

            gray[y * width + x] = val;
            hist[val]++;
        }
    }

    // 全画素数と全画素値の合計を計算
    double total_pixels = static_cast<double>(width * height);
    double total_sum = 0.0;
    for (int i = 0; i < 256; i++) {
        total_sum += static_cast<double>(i) * hist[i];
    }

    // 2. 閾値 t を 0〜254 まで動かし、クラス間分散を計算
    // 3. クラス間分散を最大化する t を採用
    int best_t = 0;
    double max_var = -1.0;

    double w1 = 0.0;   // クラス1（画素値 <= t）の画素数
    double sum1 = 0.0; // クラス1の画素値合計

    for (int t = 0; t <= 254; t++) {
        w1 += hist[t];
        sum1 += static_cast<double>(t) * hist[t];

        double w2 = total_pixels - w1;
        if (w1 == 0.0 || w2 == 0.0) {
            continue;
        }

        double sum2 = total_sum - sum1;
        double mean1 = sum1 / w1;
        double mean2 = sum2 / w2;

        double diff = mean1 - mean2;
        double between_class_var = (w1 / total_pixels) * (w2 / total_pixels) * diff * diff;

        if (between_class_var > max_var) {
            max_var = between_class_var;
            best_t = t;
        }
    }

    cout << "決定された閾値 t: " << best_t << endl;

    // 決定された閾値で二値化（グレースケール1チャンネル画像として出力）
    Image out_img(width, height, 1);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int val = gray[y * width + x];
            unsigned char bin_val = (val > best_t) ? 255 : 0;
            out_img.SetPixel(y, x, 0, bin_val);
        }
    }

    out_img.save(output_path);
    cout << "二値化画像を保存しました: " << output_path << endl;

    return 0;
}