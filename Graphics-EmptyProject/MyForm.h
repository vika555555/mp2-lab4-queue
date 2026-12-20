#pragma once
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <string>
#include <msclr/marshal_cppstd.h>
#include "D:\Git\tmp\mp2-lab4-queue\lab4\queue.h"
#include <iostream>

namespace CppWinForm1 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			std::srand(static_cast<unsigned int>(std::time(nullptr)));
			q = nullptr;
			maxSize = 10;
			headIdx = 0;
			tailIdx = -1;
			currSize = 0;
			nextItemId = 1;
			addedCount = 0;
			poppedCount = 0;
			overflowCount = 0;
			underflowCount = 0;
			DrawRingBuffer();
		}

	protected:
		~MyForm()
		{
			if (q != nullptr) {
				delete q;
				q = nullptr;
			}
			if (components)
			{
				delete components;
			}
		}

	private:
		::Queue<int>* q;
		int maxSize;
		int headIdx;
		int tailIdx;
		int currSize;
		int nextItemId;

		int addedCount;
		int poppedCount;
		int overflowCount;
		int underflowCount;

		double pPush;
		double pPop;

	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::Timer^ timer1;
	private: System::Windows::Forms::Button^ btnStart;
	private: System::Windows::Forms::Button^ btnPause;
	private: System::Windows::Forms::Button^ btnStop;
	private: System::Windows::Forms::Label^ lblSize;
	private: System::Windows::Forms::Label^ lblPPush;
	private: System::Windows::Forms::Label^ lblPPop;
	private: System::Windows::Forms::TextBox^ txtMaxSize;
	private: System::Windows::Forms::TextBox^ txtPPush;
	private: System::Windows::Forms::TextBox^ txtPPop;
	private: System::Windows::Forms::Label^ lblStats;
	private: System::Windows::Forms::Label^ lblStatus;
	private: System::ComponentModel::IContainer^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->components = (gcnew System::ComponentModel::Container());
			   this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			   this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			   this->btnStart = (gcnew System::Windows::Forms::Button());
			   this->btnPause = (gcnew System::Windows::Forms::Button());
			   this->btnStop = (gcnew System::Windows::Forms::Button());
			   this->lblSize = (gcnew System::Windows::Forms::Label());
			   this->lblPPush = (gcnew System::Windows::Forms::Label());
			   this->lblPPop = (gcnew System::Windows::Forms::Label());
			   this->txtMaxSize = (gcnew System::Windows::Forms::TextBox());
			   this->txtPPush = (gcnew System::Windows::Forms::TextBox());
			   this->txtPPop = (gcnew System::Windows::Forms::TextBox());
			   this->lblStats = (gcnew System::Windows::Forms::Label());
			   this->lblStatus = (gcnew System::Windows::Forms::Label());
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			   this->SuspendLayout();
			   // 
			   // pictureBox1
			   // 
			   this->pictureBox1->BackColor = System::Drawing::Color::White;
			   this->pictureBox1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->pictureBox1->Location = System::Drawing::Point(116, 456);
			   this->pictureBox1->Name = L"pictureBox1";
			   this->pictureBox1->Size = System::Drawing::Size(395, 337);
			   this->pictureBox1->TabIndex = 0;
			   this->pictureBox1->TabStop = false;
			   // 
			   // timer1
			   // 
			   this->timer1->Interval = 500;
			   this->timer1->Tick += gcnew System::EventHandler(this, &MyForm::timer1_Tick);
			   // 
			   // btnStart
			   // 
			   this->btnStart->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(220)), static_cast<System::Int32>(static_cast<System::Byte>(245)),
				   static_cast<System::Int32>(static_cast<System::Byte>(225)));
			   this->btnStart->Location = System::Drawing::Point(145, 183);
			   this->btnStart->Name = L"btnStart";
			   this->btnStart->Size = System::Drawing::Size(110, 45);
			   this->btnStart->TabIndex = 1;
			   this->btnStart->Text = L"Старт";
			   this->btnStart->UseVisualStyleBackColor = false;
			   this->btnStart->Click += gcnew System::EventHandler(this, &MyForm::btnStart_Click);
			   // 
			   // btnPause
			   // 
			   this->btnPause->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(248)),
				   static_cast<System::Int32>(static_cast<System::Byte>(215)));
			   this->btnPause->Enabled = false;
			   this->btnPause->Location = System::Drawing::Point(270, 183);
			   this->btnPause->Name = L"btnPause";
			   this->btnPause->Size = System::Drawing::Size(110, 45);
			   this->btnPause->TabIndex = 2;
			   this->btnPause->Text = L"Пауза";
			   this->btnPause->UseVisualStyleBackColor = false;
			   this->btnPause->Click += gcnew System::EventHandler(this, &MyForm::btnPause_Click);
			   // 
			   // btnStop
			   // 
			   this->btnStop->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(225)),
				   static_cast<System::Int32>(static_cast<System::Byte>(225)));
			   this->btnStop->Enabled = false;
			   this->btnStop->Location = System::Drawing::Point(395, 183);
			   this->btnStop->Name = L"btnStop";
			   this->btnStop->Size = System::Drawing::Size(110, 45);
			   this->btnStop->TabIndex = 3;
			   this->btnStop->Text = L"Стоп";
			   this->btnStop->UseVisualStyleBackColor = false;
			   this->btnStop->Click += gcnew System::EventHandler(this, &MyForm::btnStop_Click);
			   // 
			   // lblSize
			   // 
			   this->lblSize->AutoSize = true;
			   this->lblSize->Location = System::Drawing::Point(144, 17);
			   this->lblSize->Name = L"lblSize";
			   this->lblSize->Size = System::Drawing::Size(263, 38);
			   this->lblSize->TabIndex = 4;
			   this->lblSize->Text = L"Размер буфера (N):";
			   // 
			   // lblPPush
			   // 
			   this->lblPPush->AutoSize = true;
			   this->lblPPush->Location = System::Drawing::Point(144, 73);
			   this->lblPPush->Name = L"lblPPush";
			   this->lblPPush->Size = System::Drawing::Size(341, 38);
			   this->lblPPush->TabIndex = 5;
			   this->lblPPush->Text = L"Вероятность добавления:";
			   // 
			   // lblPPop
			   // 
			   this->lblPPop->AutoSize = true;
			   this->lblPPop->Location = System::Drawing::Point(144, 129);
			   this->lblPPop->Name = L"lblPPop";
			   this->lblPPop->Size = System::Drawing::Size(339, 38);
			   this->lblPPop->TabIndex = 6;
			   this->lblPPop->Text = L"Вероятность извлечения:";
			   // 
			   // txtMaxSize
			   // 
			   this->txtMaxSize->Location = System::Drawing::Point(404, 14);
			   this->txtMaxSize->Name = L"txtMaxSize";
			   this->txtMaxSize->Size = System::Drawing::Size(100, 45);
			   this->txtMaxSize->TabIndex = 7;
			   this->txtMaxSize->Text = L"10";
			   // 
			   // txtPPush
			   // 
			   this->txtPPush->Location = System::Drawing::Point(404, 70);
			   this->txtPPush->Name = L"txtPPush";
			   this->txtPPush->Size = System::Drawing::Size(100, 45);
			   this->txtPPush->TabIndex = 8;
			   this->txtPPush->Text = L"0.6";
			   // 
			   // txtPPop
			   // 
			   this->txtPPop->Location = System::Drawing::Point(404, 126);
			   this->txtPPop->Name = L"txtPPop";
			   this->txtPPop->Size = System::Drawing::Size(100, 45);
			   this->txtPPop->TabIndex = 9;
			   this->txtPPop->Text = L"0.4";
			   // 
			   // lblStats
			   // 
			   this->lblStats->AutoSize = true;
			   this->lblStats->Location = System::Drawing::Point(144, 255);
			   this->lblStats->Name = L"lblStats";
			   this->lblStats->Size = System::Drawing::Size(278, 190);
			   this->lblStats->TabIndex = 10;
			   this->lblStats->Text = L"Статистика:\r\nДобавлено: 0\r\nИзвлечено: 0\r\nОтказов (полна): 0\r\nПропусков (пуста): 0"
				   L"";
			   // 
			   // lblStatus
			   // 
			   this->lblStatus->AutoSize = true;
			   this->lblStatus->ForeColor = System::Drawing::Color::DimGray;
			   this->lblStatus->Location = System::Drawing::Point(144, 415);
			   this->lblStatus->Name = L"lblStatus";
			   this->lblStatus->Size = System::Drawing::Size(317, 38);
			   this->lblStatus->TabIndex = 11;
			   this->lblStatus->Text = L"Состояние: Остановлен";
			   // 
			   // MyForm
			   // 
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
			   this->ClientSize = System::Drawing::Size(630, 843);
			   this->Controls->Add(this->lblStatus);
			   this->Controls->Add(this->lblStats);
			   this->Controls->Add(this->txtPPop);
			   this->Controls->Add(this->txtPPush);
			   this->Controls->Add(this->txtMaxSize);
			   this->Controls->Add(this->lblPPop);
			   this->Controls->Add(this->lblPPush);
			   this->Controls->Add(this->lblSize);
			   this->Controls->Add(this->btnStop);
			   this->Controls->Add(this->btnPause);
			   this->Controls->Add(this->btnStart);
			   this->Controls->Add(this->pictureBox1);
			   this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.5F));
			   this->Name = L"MyForm";
			   this->Text = L"Моделирование кольцевого буфера (Очередь)";
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			   this->ResumeLayout(false);
			   this->PerformLayout();

		   }
#pragma endregion

	private: double ParseProb(System::Windows::Forms::TextBox^ tb, System::String^ name) {
		std::string s = msclr::interop::marshal_as<std::string>(tb->Text);
		for (size_t i = 0; i < s.length(); i++) {
			if (s[i] == ',') s[i] = '.';
		}
		if (s.empty()) throw std::runtime_error("Заполните все поля параметров");
		size_t idx = 0;
		double val = std::stod(s, &idx);
		if (idx != s.length() || val < 0.0 || val > 1.0) {
			throw std::runtime_error("Вероятность должна быть числом от 0 до 1");
		}
		return val;
	}

	private: int ParseSize(System::Windows::Forms::TextBox^ tb) {
		std::string s = msclr::interop::marshal_as<std::string>(tb->Text);
		if (s.empty()) throw std::runtime_error("Укажите размер буфера");
		size_t idx = 0;
		int val = std::stoi(s, &idx);
		if (idx != s.length() || val < 2 || val > 50) {
			throw std::runtime_error("Размер буфера должен быть от 2 до 50");
		}
		return val;
	}

	private: void UpdateStatsLabel() {
		lblStats->Text =
			L"Статистика:\n" +
			L"В очереди сейчас: " + currSize + L" / " + maxSize + L"\n" +
			L"Добавлено: " + addedCount + L"\n" +
			L"Извлечено: " + poppedCount + L"\n" +
			L"Отказов (переполнение): " + overflowCount + L"\n" +
			L"Пропусков (пуста): " + underflowCount;
	}

	private: System::Void btnStart_Click(System::Object^ sender, System::EventArgs^ e) {
		try {
			pPush = ParseProb(txtPPush, L"P_push");
			pPop = ParseProb(txtPPop, L"P_pop");

			if (q == nullptr) {
				maxSize = ParseSize(txtMaxSize);
				q = new ::Queue<int>(maxSize);
				headIdx = 0;
				tailIdx = -1;
				currSize = 0;
				nextItemId = 1;
				addedCount = 0;
				poppedCount = 0;
				overflowCount = 0;
				underflowCount = 0;
				txtMaxSize->Enabled = false;
			}

			timer1->Start();
			btnStart->Enabled = false;
			btnPause->Enabled = true;
			btnStop->Enabled = true;
			lblStatus->ForeColor = System::Drawing::Color::ForestGreen;
			lblStatus->Text = L"Состояние: Выполняется...";
			UpdateStatsLabel();
			DrawRingBuffer();
		}
		catch (const std::exception& ex) {
			lblStatus->ForeColor = System::Drawing::Color::Red;
			lblStatus->Text = L"Ошибка: " + gcnew System::String(ex.what());
		}
	}

	private: System::Void btnPause_Click(System::Object^ sender, System::EventArgs^ e) {
		timer1->Stop();
		btnStart->Enabled = true;
		btnPause->Enabled = false;
		btnStop->Enabled = true;
		lblStatus->ForeColor = System::Drawing::Color::DarkOrange;
		lblStatus->Text = L"Состояние: Пауза";
	}

	private: System::Void btnStop_Click(System::Object^ sender, System::EventArgs^ e) {
		timer1->Stop();
		if (q != nullptr) {
			delete q;
			q = nullptr;
		}
		currSize = 0;
		headIdx = 0;
		tailIdx = -1;
		nextItemId = 1;
		addedCount = 0;
		poppedCount = 0;
		overflowCount = 0;
		underflowCount = 0;

		txtMaxSize->Enabled = true;
		btnStart->Enabled = true;
		btnPause->Enabled = false;
		btnStop->Enabled = false;

		lblStatus->ForeColor = System::Drawing::Color::DimGray;
		lblStatus->Text = L"Состояние: Остановлен";
		UpdateStatsLabel();
		DrawRingBuffer();
	}

	private: System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e) {
		if (q == nullptr) return;

		// Обновляем вероятности на лету, если пользователь их поменял во время работы
		try {
			pPush = ParseProb(txtPPush, L"P_push");
			pPop = ParseProb(txtPPop, L"P_pop");
		}
		catch (...) {}

		double r1 = static_cast<double>(std::rand()) / RAND_MAX;
		double r2 = static_cast<double>(std::rand()) / RAND_MAX;

		// Попытка добавления элемента
		if (r1 < pPush) {
			if (!q->IsFull()) {
				q->push(nextItemId++);
				tailIdx = (tailIdx + 1) % maxSize;
				currSize++;
				addedCount++;
			}
			else {
				overflowCount++;
			}
		}

		// Попытка извлечения элемента
		if (r2 < pPop) {
			if (!q->IsEmpty()) {
				q->pop();
				headIdx = (headIdx + 1) % maxSize;
				currSize--;
				poppedCount++;
			}
			else {
				underflowCount++;
			}
		}

		UpdateStatsLabel();
		DrawRingBuffer();
	}

		private: void DrawRingBuffer() {
			int w = pictureBox1->Width;
			int h = pictureBox1->Height;
			Bitmap^ bmp = gcnew Bitmap(w, h);
			Graphics^ g = Graphics::FromImage(bmp);
			g->Clear(Color::White);
			g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

			float cx = w / 2.0f;
			float cy = h / 2.0f - 14.0f;
			float outerR = 130.0f;
			float innerR = 80.0f;
			float midR = (outerR + innerR) / 2.0f;

			// 1. Рисуем сплошное зелёное кольцо (пустой буфер)
			System::Drawing::Drawing2D::GraphicsPath^ baseRing = gcnew System::Drawing::Drawing2D::GraphicsPath();
			baseRing->AddEllipse(cx - outerR, cy - outerR, outerR * 2, outerR * 2);
			baseRing->AddEllipse(cx - innerR, cy - innerR, innerR * 2, innerR * 2);
			baseRing->FillMode = System::Drawing::Drawing2D::FillMode::Alternate;

			Brush^ greenBrush = gcnew SolidBrush(Color::FromArgb(76, 175, 80)); // Зелёный буфер
			g->FillPath(greenBrush, baseRing);

			// 2. Закрашиваем белым дугу от Head до Tail (то, что сейчас находится в буфере)
			std::vector<int> values(maxSize, 0);
			if (q != nullptr && currSize > 0) {
				::Queue<int> temp(*q);
				for (int i = 0; i < currSize; i++) {
					int idx = (headIdx + i) % maxSize;
					values[idx] = temp.pop();
				}

				float stepAngle = 360.0f / maxSize;
				float startAngle = -90.0f + headIdx * stepAngle;
				float sweepAngle = currSize * stepAngle;

				System::Drawing::Drawing2D::GraphicsPath^ whiteArc = gcnew System::Drawing::Drawing2D::GraphicsPath();
				if (currSize == maxSize) {
					// Если буфер полон — закрашиваем белым всё кольцо целиком
					whiteArc->AddEllipse(cx - outerR, cy - outerR, outerR * 2, outerR * 2);
					whiteArc->AddEllipse(cx - innerR, cy - innerR, innerR * 2, innerR * 2);
					whiteArc->FillMode = System::Drawing::Drawing2D::FillMode::Alternate;
				}
				else {
					whiteArc->AddArc(cx - outerR, cy - outerR, outerR * 2, outerR * 2, startAngle, sweepAngle);
					whiteArc->AddArc(cx - innerR, cy - innerR, innerR * 2, innerR * 2, startAngle + sweepAngle, -sweepAngle);
					whiteArc->CloseFigure();
				}
				g->FillPath(Brushes::White, whiteArc);
			}

			// 3. Рисуем контуры кольца, разделительные риски ячеек и значения
			Pen^ borderPen = gcnew Pen(Color::FromArgb(46, 125, 50), 2.0f);
			g->DrawEllipse(borderPen, cx - outerR, cy - outerR, outerR * 2, outerR * 2);
			g->DrawEllipse(borderPen, cx - innerR, cy - innerR, innerR * 2, innerR * 2);

			float cellAngle = 360.0f / maxSize;
			Pen^ tickPen = gcnew Pen(Color::FromArgb(180, 210, 180), 1.0f);
			System::Drawing::Font^ cellFont = gcnew System::Drawing::Font("Segoe UI", 9.5f, FontStyle::Bold);
			System::Drawing::Font^ idxFont = gcnew System::Drawing::Font("Segoe UI", 8.0f);
			StringFormat^ sf = gcnew StringFormat();
			sf->Alignment = StringAlignment::Center;
			sf->LineAlignment = StringAlignment::Center;

			for (int i = 0; i < maxSize; i++) {
				float angleDeg = -90.0f + i * cellAngle;
				float rad = angleDeg * (float)(Math::PI / 180.0);
				float midRad = (angleDeg + cellAngle / 2.0f) * (float)(Math::PI / 180.0);

				// Тонкая разделительная линия сектора
				float x1 = cx + innerR * (float)std::cos(rad);
				float y1 = cy + innerR * (float)std::sin(rad);
				float x2 = cx + outerR * (float)std::cos(rad);
				float y2 = cy + outerR * (float)std::sin(rad);
				g->DrawLine(tickPen, x1, y1, x2, y2);

				// Проверяем, входит ли ячейка i в занятый диапазон [headIdx .. tailIdx]
				bool isOccupied = false;
				if (currSize > 0) {
					int offset = (i - headIdx + maxSize) % maxSize;
					if (offset < currSize) isOccupied = true;
				}

				// Значение элемента внутри белой области
				if (isOccupied) {
					float tx = cx + midR * (float)std::cos(midRad);
					float ty = cy + midR * (float)std::sin(midRad);
					g->DrawString(values[i].ToString(), cellFont, Brushes::DarkGreen, tx, ty, sf);
				}

				// Номер индекса снаружи кольца
				float ix = cx + (outerR + 18.0f) * (float)std::cos(midRad);
				float iy = cy + (outerR + 18.0f) * (float)std::sin(midRad);
				g->DrawString("[" + i + "]", idxFont, Brushes::DimGray, ix, iy, sf);
			}

			// 4. Указатели Head и Tail внутри кольца
			if (q != nullptr && currSize > 0) {
				float headRad = (-90.0f + (headIdx + 0.5f) * cellAngle) * (float)(Math::PI / 180.0);
				float tailRad = (-90.0f + (tailIdx + 0.5f) * cellAngle) * (float)(Math::PI / 180.0);

				float hx = cx + (innerR - 22.0f) * (float)std::cos(headRad);
				float hy = cy + (innerR - 22.0f) * (float)std::sin(headRad);
				g->DrawString("H", cellFont, Brushes::ForestGreen, hx, hy, sf);

				float tlx = cx + (innerR - 38.0f) * (float)std::cos(tailRad);
				float tly = cy + (innerR - 38.0f) * (float)std::sin(tailRad);
				g->DrawString("T", cellFont, Brushes::Crimson, tlx, tly, sf);
			}

			// 5. Текст в центре и легенда снизу
			g->DrawString("В буфере:\n" + currSize + " из " + maxSize, cellFont, Brushes::Black, cx, cy, sf);
			g->DrawString("Зелёный — свободно   Белый — занято в буфере   H — Head, T — Tail", idxFont, Brushes::DimGray, 10.0f, (float)(h - 24));

			pictureBox1->Image = bmp;
		}
	};
}
