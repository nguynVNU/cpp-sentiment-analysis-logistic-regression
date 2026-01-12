# C++ Sentiment Analysis Project

Dự án triển khai thuật toán **Logistic Regression** from scratch bằng ngôn ngữ **C++** để phân tích cảm xúc (tích cực/tiêu cực) dựa trên bộ dữ liệu **Amazon Customer Reviews**.

Dự án tập trung vào tối ưu hóa bộ nhớ và tốc độ xử lý để có thể huấn luyện trên hàng triệu dòng dữ liệu văn bản ngay trên máy tính cá nhân.

## 🚀 Tính năng nổi bật (Key Features)

* **High Performance:** Viết hoàn toàn bằng C++ với cờ tối ưu hóa `-O3`.
* **Memory Efficiency:**
    * Sử dụng cơ chế **Streaming** (đọc từng dòng) để xử lý file dữ liệu lớn (>1GB) mà không cần load hết vào RAM.
    * Cấu trúc dữ liệu **Sparse Vector** (Vectơ thưa) giúp giảm lượng RAM tiêu thụ hàng nghìn lần so với Dense Vector.
* **Custom Implementation:** Tự cài đặt các thuật toán cốt lõi:
    * Tokenization & Text Preprocessing.
    * Dictionary Building (Xây dựng từ điển với bộ lọc tần suất).
    * Logistic Regression với Stochastic Gradient Descent (SGD).
* **Model Persistence:** Hỗ trợ lưu và load mô hình (weights & bias) dưới dạng binary.

## 📂 Cấu trúc dự án (Project Structure)

```text
├── data/                   # Chứa file dữ liệu (train.ft.txt, test.ft.txt)
├── include/                # Các file header (.hpp)
│   ├── DataLoader.hpp
│   ├── FeatureExtractor.hpp
│   ├── LogisticRegression.hpp
│   ├── SparseVector.hpp
│   ├── Utils.hpp
│   └── Vocabulary.hpp
├── models/                 # Nơi lưu file model sau khi train (.bin, .txt)
├── src/                    # Mã nguồn chính (.cpp)
│   ├── DataLoader.cpp
│   ├── LogisticRegression.cpp
│   ├── Utils.cpp
│   ├── Vocabulary.cpp
│   └── main.cpp
└── README.md

```markdown
## 🛠 Yêu cầu hệ thống (Prerequisites)

* Trình biên dịch C++ (G++, Clang, hoặc MSVC) hỗ trợ chuẩn C++17 trở lên.
* Bộ dữ liệu Amazon Reviews (định dạng FastText).
    * File train: `train.ft.txt`
    * File test: `test.ft.txt`

## ⚙️ Hướng dẫn cài đặt & Chạy (Build & Run)

### 1. Biên dịch (Compile)
Mở terminal tại thư mục gốc của dự án và chạy lệnh sau:

```bash
g++ -O3 -I include src/main.cpp src/DataLoader.cpp src/Vocabulary.cpp src/LogisticRegression.cpp src/Utils.cpp -o main
### 2. Chạy chương trình
```bash
# Windows
.\main.exe

# Linux/MacOS
./main

1.  **Train model mới (Option 1):
    * Chương trình sẽ quét dữ liệu để xây dựng từ điển (Vocabulary).
    * Sau đó thực hiện huấn luyện (Training) và lưu model vào thư mục `models/`.

2.  **Load model đã có (Option 2):**
    * Load file `vocab.txt` và `sentiment_model.bin` từ lần train trước.
    * Tiết kiệm thời gian không cần train lại.

**Chế độ Demo:**
Sau khi Train hoặc Load xong, bạn có thể nhập trực tiếp một câu tiếng Anh bất kỳ để máy dự đoán.
* Ví dụ: *"This product is amazing!"* -> **Tích cực**
* Ví dụ: *"Waste of money, do not buy."* -> **Tiêu cực**

## 🧠 Chi tiết kỹ thuật (Technical Details)

### 1. Advanced Preprocessing (Tiền xử lý nâng cao)
Quy trình làm sạch dữ liệu được nâng cấp với các kỹ thuật NLP:
* **Normalization:** Chuyển toàn bộ văn bản về chữ thường (Lowercase) và loại bỏ dấu câu/ký tự đặc biệt.
* **Stopword Removal:** Sử dụng `std::unordered_set` để lọc bỏ các từ dừng (stopwords) phổ biến trong tiếng Anh (như "the", "is", "at", "which"...) giúp giảm nhiễu và kích thước bộ nhớ.
* **N-grams (Bigrams):** Tự động sinh các cặp từ liền kề (ví dụ: *"not good"* $\rightarrow$ `not_good`). Kỹ thuật này giúp mô hình nắm bắt được **ngữ cảnh phủ định**, khắc phục nhược điểm của phương pháp Bag-of-Words truyền thống.

### 2. Feature Extraction & Vectorization (Trích chọn đặc trưng)
Thay vì sử dụng phương pháp Bag-of-Words đơn thuần, dự án áp dụng kỹ thuật **Bag-of-N-grams** kết hợp với **Sparse Vectorization**:

* **Vocabulary Mapping:** Xây dựng từ điển gồm 100.000 đặc trưng quan trọng nhất (bao gồm cả Unigrams và Bigrams). Mỗi đặc trưng được ánh xạ sang một số nguyên duy nhất (Integer ID).
* **Sparse Representation (Biểu diễn thưa):**
    * Thay vì lưu trữ một vector khổng lồ kích thước 100.000 chiều (Dense Vector) chứa toàn số 0 gây tràn bộ nhớ.
    * Dự án tự cài đặt cấu trúc **Sparse Vector**: Chỉ lưu trữ danh sách các cặp `{FeatureID, Value}` của những từ thực sự xuất hiện trong câu.
    * **Kết quả:** Giảm dung lượng RAM tiêu thụ hàng nghìn lần, cho phép huấn luyện 1 triệu dòng dữ liệu mượt mà trên máy tính cá nhân.

### 3. Model Algorithm
* **Model:** Logistic Regression.
* **Activation Function:** Sigmoid (có xử lý chống tràn số).
* **Optimization:** Stochastic Gradient Descent (SGD).
* **Loss Function:** Log-Loss (Implicitly minimized via gradient update).

## 📝 Author
* **Họ và tên:** [Điền Tên Bạn]
* **Mã sinh viên:** [Điền MSSV]
* **Môn học:** Học máy (Machine Learning)