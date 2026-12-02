void zh1() {
	/*
	1. Olvassa be a cat3 képet szürkeskálában.
	2. Globális küszöböléssel állítsa elő a kismacska maszkját. Használjon rögzített küszöbértéket.
	3. Mentse el a maszkot macska_stud.png néven.
	*/
	cv::Mat img = cv::imread("cat3.jpg", IMREAD_GRAYSCALE);
	cv::Mat mask;
	threshold(img, mask, 110, 255, THRESH_BINARY);
	cv::imshow("img", img);
	cv::imshow("mask", mask);
	waitKey();
}

void zh2() {
	/*
	1. Olvassa be a cat3 képet szürkeskálában.
	2. Távolítsa el a hátteret vágás (speciális küszöbölés, mely az előtér intenzitásértékét megőrzi) segítéségével.
	3. Mentse el a maszkot macska2_stud.png néven.
	*/
	cv::Mat img = cv::imread("cat3.jpg", IMREAD_GRAYSCALE);
	cv::Mat dest;
	threshold(img, dest, 100, 255, THRESH_TOZERO);
	cv::imshow("img", img);
	cv::imshow("dest", dest);
	waitKey();
}

void zh3() {
	/*
	1. Olvassa be a cat3 képet színesben.
	2. Alakítsa a képet szürkeárnyalatossá.
	3. Automatikus (globális) küszöböléssel határozza meg a macska maszkját.
	4. Mentse el a maszkot macska3_stud.png néven.
	*/
	cv::Mat img = cv::imread("cat3.jpg", IMREAD_COLOR);
	cv::Mat mask, gray;
	cv::cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, mask, 0, 255, THRESH_OTSU);
	cv::imshow("img", img);
	cv::imshow("gray", mask);
	waitKey();
}

void zh4() {
	/*
	Folytassa a feladat3-at.
	1. Hozzon létre mély másolatot az eredeti képről.
	2. A macska maszkját felhasználva távolítsa el a hátteret a másolatról.
	3. Mentse az eredeti és a másolat képet eredeti_stud.png, masolat_stud.png néven.
	*/
	cv::Mat img = cv::imread("cat3.jpg", IMREAD_COLOR);
	cv::Mat mask, gray;
	cv::cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, mask, 0, 255, THRESH_OTSU);

	cv::Mat img_deep_copy = img.clone();

	img_deep_copy.setTo(0, 255 - mask);

	cv::imshow("img", img);
	cv::imshow("gray", img_deep_copy);
	waitKey();
}

void zh5() {
	/*
	Folytassa a feladat3-at.
	1. Hozzon létre egy az eredetivel azonos méretű és típusú, kék képet.
	2. Másolja át rá a macskát a Feladat3-nál megkapott maszk segítségével.
	3. Jelenítse meg az eredményt.
	*/
	cv::Mat img = cv::imread("cat3.jpg", IMREAD_COLOR);
	cv::Mat mask, gray;
	cv::Mat blue(img.size(), img.type());
	blue.setTo(Scalar(255, 0, 0));
	cv::cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, mask, 0, 255, THRESH_OTSU);
	img.copyTo(blue, mask);
	cv::imshow("img", img);
	cv::imshow("gray", blue);
	waitKey();
}

void zh6() {
	/*
	1. Olvassa be a cat3.jpg képet színesben.
	2. Végezzen hisztogramkiegyenlítést (Lab színtérben).
	3. Mentse az eredményképet.
	4. Miért érdemes a Lab színtérben végezni a kiegyenlítést?
	*/
	cv::Mat img = cv::imread("cat3.jpg", IMREAD_COLOR);
	cv::Mat img_lab;
	cv::cvtColor(img, img_lab, COLOR_BGR2Lab);
	vector<cv::Mat> chs;
	split(img_lab, chs);
	equalizeHist(chs[0], chs[0]);
	cv::Mat dest;
	merge(chs, img_lab);
	cv::cvtColor(img_lab, dest, COLOR_Lab2BGR);
	cv::imshow("img", img);
	cv::imshow("dest", dest);
	waitKey();
	/*
	A Lab színtér szétválasztja a világossági (fényerő) és a színinformációkat, így a kontrasztjavítás során nem torzulnak a kép eredeti színei.
	*/
}

void zh8() {
	/*
	1. Olvasd be az ursula.jpg fájlt.
	2. Jelöld ki a bal felső sarokban lévő 90 pixel széles, 60 magas téglalapot.
	3. Határozd meg az átlagos színt.
	4. Jelöld ki a bal felső sarokban lévő 90 pixel széle, 100 magas téglalapot.
	5. Színezd át a téglalapot az előbb számot átlagszínre.
	6. Jelöld ki a 100 pixel széles és 110 pixel magas téglalapot, és a kép ezen részét mosd el 5x5-ös mediánszűrővel.
	7. Jelenítsd meg a teljes képet.
	*/
	cv::Mat img = cv::imread("ursula.jpg");
	Rect r(0, 0, 90, 60);
	cv::Mat crop;
	crop = img(r);
	Scalar avg_scalar = mean(crop);
	Scalar color(round(avg_scalar[0]), round(avg_scalar[1]), round(avg_scalar[2]));
	Rect r2(0, 0, 90, 100);
	img(r2).setTo(avg_scalar);
	Rect r3(0, 0, 100, 110);
	medianBlur(img(r3), img(r3), 5);
	cv::imshow("img", img);
	waitKey();
}

void zh9() {
	/*
	1. Olvassa be a cat3.jpg képet.
	2. Jelenítse meg.
	3. Minden második sor és minden második oszlop közös celláját állítsa át feketére.
	4. Jelenítse meg az eredményképet egy új ablakban
	5. Erodálja az eredményképet egy 3x3-as, kereszt alakú struktúraelemmel.
	6. Jelenítse meg az eredményképet egy új ablakban
	*/
	cv::Mat img = cv::imread("cat3.jpg");
	cv::imshow("before", img);
	
	for (int i = 0; i < img.rows; i += 2) {
		for (int j = 0; j < img.cols; j += 2) {
			img.at<Vec3b>(i, j) = 0;
		}
	}

	cv::imshow("after", img);
	erode(img, img, getStructuringElement(MORPH_CROSS, Size(3, 3)));
	cv::imshow("eroded", img);
	waitKey();
}

void zh10() {
	/*
	1. Olvassa be a fenyok.jpg képet színesben.
	2. Alakítsa szürkeskálássá.
	3. 7x7-es mediánszűrővel mossa a szürkeárnyalatos képet.
	4. Alkalmazzon Laplace gradiensoperátort. Az eredmény (ddepth) legyen egy bájtos előjel nélküli kép.
	5. Küszöbölje a gradiensképet 10-es küszöbértékkel.
	6. Dilatálja a kapott élképet.
	7. Feketével rajzolja át az éleket a színes képre (setTo)
	8. Jelenítse meg az eredményt.
	*/
	cv::Mat img = cv::imread("fenyok.jpg", IMREAD_COLOR);
	cv::Mat gray;
	cv::cvtColor(img, gray, COLOR_BGR2GRAY);
	medianBlur(gray, gray, 7);
	Laplacian(gray, gray, CV_8U);
	threshold(gray, gray, 10, 255, THRESH_BINARY);
	dilate(gray, gray, Mat());
	img.setTo(Scalar(0, 0, 0), gray);
	cv::imshow("img", img);
	waitKey();
}

void zh11() {
	/*
	1. A macska kép küszöbölésénél lyukak maradtak a képen.
	2. A külső kontúrokat gyűjtse be.
	3. Rajzolja ki telítve.
	4. Ezt a maszkot használja arra, hogy a macskát átmásolja a kék háttérre.
	*/
	cv::Mat img = cv::imread("cat3.jpg", IMREAD_COLOR);
	cv::Mat mask, gray;
	cv::cvtColor(img, gray, COLOR_BGR2GRAY);
	threshold(gray, mask, 0, 255, THRESH_OTSU);
	vector<vector<Point>> conts;
	cv::findContours(mask, conts, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
	cv::Mat filled_mask = cv::Mat::zeros(mask.size(), CV_8UC1);
	cv::drawContours(filled_mask, conts, -1, 255, FILLED);
	cv::Mat blue(img.size(), img.type());
	blue.setTo(Scalar(255, 0, 0));
	img.copyTo(blue, filled_mask);
	cv::imshow("img", img);
	cv::imshow("gray", blue);
	waitKey();
}

void zh12() {
	/*
	1. Olvassa be a labdát színesben.
	2. HSV színtérben határozza meg a lila színű labda maszkját (hiányosság, vagy zaj elfogadott).
	*/
	cv::Mat img = cv::imread("tennis_balls.jpg", IMREAD_COLOR);
	cv::Mat hsv, mask;
	cv::cvtColor(img, hsv, COLOR_BGR2HSV);
	cv::inRange(hsv, Scalar(125, 50, 50), Scalar(160, 255, 255), mask);
	cv::imshow("img", img);
	cv::imshow("mask", mask);
	waitKey();
}
