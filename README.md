# GSR-Based Emotion Detection Using Machine Learning

## 1. Project Overview

GSR-Based Emotion Detection is a multidisciplinary project that uses Galvanic Skin Response (GSR) measurements and Machine Learning techniques to identify physiological response patterns associated with different emotional categories.

The system collects GSR readings using a GSR sensor connected to an Arduino UNO R4 WiFi. An OLED display provides real-time feedback, while the collected data is processed using Machine Learning algorithms to classify the readings into CALM, NORMAL, and STRESSED categories.

The project also uses CTGAN (Conditional Tabular Generative Adversarial Network) to generate synthetic data and increase the size of the training dataset.

## 2. Problem Statement

Emotional stress and physiological changes are closely associated. However, continuously observing these changes manually can be difficult.

This project aims to develop a low-cost system that collects GSR readings and uses Machine Learning to classify physiological response patterns into different categories.

## 3. Project Objectives

- Collect physiological data using a GSR sensor.
- Measure and process GSR readings using Arduino.
- Display readings and classification results on an OLED display.
- Develop a Machine Learning-based classification system.
- Generate synthetic data using CTGAN.
- Compare multiple Machine Learning algorithms.
- Evaluate model performance using real test data.

## 4. Hardware Requirements

- Arduino UNO R4 WiFi
- GSR Sensor
- SSD1306 OLED Display (128 × 32)
- Jumper Wires
- Breadboard
- USB Cable

## 5. Software and Technologies

- Arduino IDE
- Python
- Google Colab
- Jupyter Notebook
- Pandas
- NumPy
- Matplotlib
- Scikit-learn
- SDV (Synthetic Data Vault)
- CTGAN
- Git and GitHub

## 6. System Architecture

The project follows this workflow:

1. The GSR sensor collects physiological readings.
2. Arduino reads 20 GSR samples at 500 ms intervals.
3. The average GSR value is calculated.
4. The OLED displays the participant information and classification.
5. The average GSR reading is transmitted through Serial Monitor.
6. The dataset is processed using Python.
7. CTGAN generates synthetic training samples.
8. Six Machine Learning algorithms are trained and evaluated.
9. Model performance is compared using evaluation metrics.

## 7. Dataset Description

The original dataset contains 375 records with the following features:

| Feature | Description |
|---|---|
| AGE | Participant age |
| GENDER | Participant gender |
| AVG GSR | Average GSR measurement |

The dataset is divided into:
- 300 records for real training data.
- 75 records for real testing data.

The test dataset is kept separate from CTGAN training and model training to evaluate performance on unseen real records.

## 8. Emotion Classification

The current ML implementation uses the following GSR thresholds:

| Average GSR | Classification |
|---|---|
| Below 200 | CALM |
| 200–999 | NORMAL |
| 1000 and above | STRESSED |

These categories represent GSR-based classifications and should not be interpreted as clinically validated emotional states.

## 9. Synthetic Data Generation Using CTGAN

CTGAN (Conditional Tabular Generative Adversarial Network) is used to generate synthetic tabular data based on the real training dataset.

The process involves:

1. Preparing the real training dataset.
2. Defining metadata for numerical and categorical features.
3. Training the CTGAN synthesizer.
4. Generating 400 synthetic records.
5. Comparing real and synthetic data distributions.
6. Combining real training data with synthetic data for model training.

The final augmented training dataset contains 700 records.

## 10. Machine Learning Algorithms

Six Machine Learning algorithms are implemented and compared:

1. Decision Tree Classifier
2. Gaussian Naive Bayes
3. Support Vector Machine (SVM)
4. Logistic Regression
5. K-Nearest Neighbors (KNN)
6. AdaBoost Classifier

## 11. Model Performance

The models were evaluated using 75 unseen real test records.

| Algorithm | Accuracy |
|---|---:|
| Decision Tree | 100% |
| AdaBoost | 100% |
| Gaussian Naive Bayes | 98.67% |
| Logistic Regression | 97.33% |
| SVM | 96.00% |
| KNN | 94.67% |

The Decision Tree and AdaBoost achieved the highest accuracy in this evaluation.

**Note:** The classification labels are generated using predefined GSR thresholds. Therefore, these accuracy results measure how well the models reproduce those threshold-based labels, not independently verified human emotional states.

## 12. Repository Structure

```text
GSR-Emotion-Detection/
│
├── dataset/
│   ├── gsr_raw_dataset.csv
│   ├── gsr_ml_dataset.csv
│   ├── gsr_ml_dataset_augmented.csv
│   └── synthetic_data.csv
│
├── hardware/
│   ├── GSR_Emotion_Detection.ino
│   └── circuit_diagram.png
│
├── results/
│   ├── model_comparison.csv
│   ├── new_emotion_predictions.csv
│   ├── real_test_predictions.csv
│   ├── confusion_matrix.png
│   │
│   └── graphs/
│       ├── emotion_distribution.png
│       ├── age_vs_gsr.png
│       ├── gsr_boxplot.png
│       ├── gsr_distribution.png
│       ├── real_vs_synthetic.png
│       └── model_comparison.png
│
├── MULTIPROJECT_ML.ipynb
└── README.md
```

## 13. How to Run the Project

### Hardware Setup

1. Connect the GSR sensor to the Arduino UNO R4 WiFi.
2. Connect the OLED display using I2C.
3. Open `GSR_Emotion_Detection.ino` in Arduino IDE.
4. Select Arduino UNO R4 WiFi and the appropriate COM port.
5. Upload the program.
6. Open Serial Monitor at 9600 baud.
7. Enter participant details and collect GSR readings.

### Machine Learning Implementation

1. Open `MULTIPROJECT_ML.ipynb` in Google Colab or Jupyter Notebook.
2. Upload the original dataset.
3. Execute the notebook cells.
4. Train the CTGAN synthesizer.
5. Generate synthetic data.
6. Train and evaluate the six classification algorithms.
7. Review the generated results and visualizations.

## 14. Future Scope

- Improve classification through larger and more diverse real-world datasets.
- Calibrate GSR measurements across different hardware and participants.
- Explore additional physiological signals such as heart rate.
- Develop a real-time dashboard for monitoring readings.
- Validate the classification system using independently collected emotional-state labels.
- Explore deployment through a mobile or web application.

## 15. Conclusion

This project demonstrates the integration of embedded systems, physiological data collection, synthetic data generation, and Machine Learning.

By combining Arduino-based GSR monitoring with CTGAN and multiple classification algorithms, the system provides a foundation for exploring physiological response-based emotion categorization.

---

**Project:** GSR-Based Emotion Detection Using Machine Learning  
**Repository:** [GSR-Emotion-Detection](https://github.com/AshwinGanta/GSR-Emotion-Detection)
