#include <iostream>
#include <vector>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <limits>
#include <chrono>
#include <iomanip>
#include "../include/DataLoader.hpp"
#include "../include/Vocabulary.hpp"
#include "../include/FeatureExtractor.hpp"
#include "../include/LogisticRegression.hpp"


double estimateMemoryUsage(const Vocabulary& vocab, int numFeatures) {
    double vocabSize = vocab.size() * (10 + 4); 
    double modelSize = numFeatures * 8; 
    return (vocabSize + modelSize) / (1024.0 * 1024.0);
}

int main() {
    DataLoader loader("data/train.ft.txt");
    Vocabulary vocab;
    RawData data;
    LogisticRegression model(100000, 0.01);
    FeatureExtractor extractor(vocab);
    int choice;

    std::string vocabPath = "models/vocab.txt";
    std::string modelPath = "models/sentiment_model.bin";
    std::string lossLogPath = "training_loss.csv";

    std::cout << "Train: 1" << std::endl;
    std::cout << "Load model co san: 2" << std::endl;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    double trainingTime = 0.0;
    double accuracy = 0.0;
    double ramUsage = 0.0;
    
    if (choice == 2) {
        std::ifstream f1(vocabPath);
        std::ifstream f2(modelPath);

        if (f1.good() && f2.good()) {

            vocab.load(vocabPath);
            model.loadModel(modelPath);
            std::cout << "Check: ok" << std::endl;
        } else {
            std::cout << "Khong co mo hinh co san -> Train" << std::endl;
            choice = 1;
        }
    }

    if (choice == 1) {
        std::cout << "" << std::endl;
        auto start = std::chrono::high_resolution_clock::now();
        int count = 0;
        int limit = 3600000;
        std::cout << "Dang xay tu dien" << std::endl;
        while (loader.getNextExample(data) && count < limit) {
            std::vector<std::string> tokens = Utils::preprocess(data.text);
            for (const auto& token : tokens) {
                vocab.addToken(token);
            }
            count++;
            if (count % 200000 == 0) {
                std::cout << count*100.0/limit << "%" << std::endl;
            }
        }
        vocab.buildAndFilter(100000); 

        std::cout << "Vocab size: " << vocab.size() << std::endl;
        vocab.save(vocabPath);
        /////////////////////////////////////////////////////////////////////////////////////////////////////////
        std::ofstream lossFile(lossLogPath);
        lossFile << "Iteration,Loss" << std::endl; 
        DataLoader trainLoader("data/train.ft.txt");
        count = 0;
        double currentBatchLoss = 0.0;
        int batchSize = 1000;

        while (trainLoader.getNextExample(data) && count < limit) {
            SparseVector x = extractor.extract(data.text);
            double loss = model.computeLoss(x, data.label);
            currentBatchLoss += loss;
            model.update(x, data.label);
            count++;
            if (count % 200000 == 0) {
                std::cout << count*100.0/limit << "%" << std::endl;
            }
            if (count % batchSize == 0) {
                double avgLoss = currentBatchLoss / batchSize;
                lossFile << count << "," << avgLoss << std::endl;
                currentBatchLoss = 0.0; 
            }
        }

        model.saveModel(modelPath);
        lossFile.close();
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;
        trainingTime = elapsed.count(); 
        std::cout << "Train xong" << std::endl;

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        ramUsage = estimateMemoryUsage(vocab, 100000);
        DataLoader testLoader("data/test.ft.txt");
        int correct = 0;
        int total = 0;
        int TP = 0, TN = 0, FP = 0, FN = 0;

        while (testLoader.getNextExample(data)) {
            SparseVector x = extractor.extract(data.text);

            double probability = model.predict(x);
            int prediction = (probability >= 0.5) ? 1 : 0;

            if (prediction == data.label) correct++;
            if (prediction == 1 && data.label == 1) TP++;       
            else if (prediction == 0 && data.label == 0) TN++;  
            else if (prediction == 1 && data.label == 0) FP++;  
            else if (prediction == 0 && data.label == 1) FN++;
            total++;

            if (total % 50000 == 0) {
                std::cout << "Da kiem tra: " << total << " mau..." << std::endl;
            }
        }
        
        std::cout << "TP: " << TP << " | FN: " << FN << std::endl;
        std::cout << "FP: " << FP << " | TN: " << TN << std::endl;
        double accuracy = (double)correct / total * 100.0;
        // --- BẢNG KẾT QUẢ ĐỂ CHỤP ẢNH BÁO CÁO ---
        std::cout << "\n==============================================" << std::endl;
        std::cout << "       KET QUA THUC NGHIEM (REPORT DATA)      " << std::endl;
        std::cout << "==============================================" << std::endl;
        std::cout << std::fixed << std::setprecision(2); // Làm tròn 2 số thập phân
        std::cout << "1. So luong mau Train   : " << 1000000 << " mau" << std::endl;
        std::cout << "2. So luong mau Test    : " << total << " mau" << std::endl;
        std::cout << "3. Thoi gian huan luyen : " << trainingTime << " giay (" << trainingTime/60.0 << " phut)" << std::endl;
        std::cout << "4. Do chinh xac (ACC)   : " << accuracy << " %" << std::endl;
        std::cout << "5. RAM tieu thu (Est.)  : ~" << ramUsage << " MB (Sieu nhe!)" << std::endl;
        std::cout << "==============================================" << std::endl;
    }

    std::cout << "\nTest 1 cmt bat ky" << std::endl;
    std::cout << "Nhap mot cau tieng Anh: ";
    std::cin.ignore();
    std::string inputSentence;
    
    while (true) {
        std::cout << "\nNhap mot cau tieng Anh (hoac 'exit' de thoat): ";
        std::getline(std::cin, inputSentence);
        if (inputSentence == "exit") break;
        SparseVector x = extractor.extract(inputSentence);
        double score = model.predict(x);
        std::cout << "Xac suat tich cuc: " << score * 100 << "%" << std::endl;
        if (score >= 0.5) {
            std::cout << "=> KET QUA: TICH CUC :))))" << std::endl;
        } else {
            std::cout << "=> KET QUA: TIEU CUC :((((" << std::endl;
        }
    }
    return 0;
}