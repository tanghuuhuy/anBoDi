	//Chương trình vẽ 1 hình lập phương đơn vị theo mô hình lập trình OpenGL hiện đại

	#include "Angel.h"  /* Angel.h là file tự phát triển (tác giả Prof. Angel), có chứa cả khai báo includes glew và freeglut*/


	// remember to prototype
	void generateGeometry( void );
	void initGPUBuffers( void );
	void shaderSetup( void );
	void display( void );
	void keyboard( unsigned char key, int x, int y );


	typedef vec4 point4;
	typedef vec4 color4;
	using namespace std;


	#pragma region
	vec4 black = color4(0.0, 0.0, 0.0, 1.0);
	vec4 red = color4(1.0, 0.0, 0.0, 1.0);
	vec4 yellow = color4(1.0, 1.0, 0.0, 1.0);
	vec4 green = color4(0.0, 1.0, 0.0, 1.0);
	vec4 blue = color4(0.0, 0.0, 1.0, 1.0);
	vec4 magenta = color4(1.0, 0.0, 1.0, 1.0);
	vec4 pink = color4(1.0, 0.9, 1.0, 1.0);
	vec4 cyan = color4(0.0, 1.0, 1.0, 1.0);
	vec4 grey = color4(0.25, 0.25, 0.25, 1.0);
	vec4 silver = color4(0.75, 0.75, 0.75, 1.0);
	vec4 white = color4(1.0, 1.0, 1.0, 1.0);
	vec4 redDark = color4(0.65, 0, 0, 1.0);
	vec4 yellowLight = color4(1.0, 1.0, 0.75, 1.0);
	#pragma endregion Màu mẫu 

	#pragma region
	mat4 model, projection, view;
	// Số các đỉnh của các tam giác
	const int NumPoints = 36;
	const int soDinhHLP = 36;
	const int soDinhHinhTru = 144;
	const int soDinhCau = 360;
	//int Index = 0;
	point4 points[soDinhHLP + soDinhHinhTru + soDinhCau]; /* Danh sách các đỉnh của các tam giác cần vẽ*/
	color4 colors[soDinhHLP + soDinhHinhTru + soDinhCau]; /* Danh sách các màu tương ứng cho các đỉnh trên*/
	vec3 normal[soDinhHLP + soDinhHinhTru + soDinhCau];
	point4 DinhHLP[8]; /* Danh sách 8 đỉnh của hình lập phương*/
	color4 MauHLP[8];
	point4 DinhHtru[26];
	color4 MauHtru[26];
	point4 DinhHinhCau[62];
	color4 MauHcau[62];
	GLfloat but[3] = { -0.02 ,-0.005,-0.02 };
	float QuayCamera[5] = { 0,0,0,0,0 };
	int on = 0;
	GLuint program, loc_vNormal, model_loc, projection_loc, view_loc;
	#pragma endregion Các biến tính toán trong bộ nhớ
	GLfloat dr = M_PI / 180;



	GLfloat mauAnhSang = 1.0; //Màu của ánh sáng
	mat4 model_GH;

	point4 vertices[8];
	color4 vertex_colors[8]; /*Danh sách các màu tương ứng cho 8 đỉnh hình lập phương*/
	vec3 normals[NumPoints]; /*Danh sách các vector pháp tuyến ứng với mỗi đỉnh*/

	void initCube()
	{
		// Gán giá trị tọa độ vị trí cho các đỉnh của hình lập phương
		vertices[0] = point4(-0.5, -0.5, 0.5, 1.0);
		vertices[1] = point4(-0.5, 0.5, 0.5, 1.0);
		vertices[2] = point4(0.5, 0.5, 0.5, 1.0);
		vertices[3] = point4(0.5, -0.5, 0.5, 1.0);
		vertices[4] = point4(-0.5, -0.5, -0.5, 1.0);
		vertices[5] = point4(-0.5, 0.5, -0.5, 1.0);
		vertices[6] = point4(0.5, 0.5, -0.5, 1.0);
		vertices[7] = point4(0.5, -0.5, -0.5, 1.0);

		// Gán giá trị màu sắc cho các đỉnh của hình lập phương	
		vertex_colors[0] = color4(0.0, 0.0, 0.0, 1.0); // black
		vertex_colors[1] = color4(1.0, 0.0, 0.0, 1.0); // red
		vertex_colors[2] = color4(1.0, 1.0, 0.0, 1.0); // yellow
		vertex_colors[3] = color4(0.0, 1.0, 0.0, 1.0); // green
		vertex_colors[4] = color4(0.0, 0.0, 1.0, 1.0); // blue
		vertex_colors[5] = color4(1.0, 0.0, 1.0, 1.0); // magenta
		vertex_colors[6] = color4(1.0, 1.0, 1.0, 1.0); // white
		vertex_colors[7] = color4(0.0, 1.0, 1.0, 1.0); // cyan
	}
	int Index = 0;
	void quad(int a, int b, int c, int d)  /*Tạo một mặt hình lập phương = 2 tam giác, gán màu cho mỗi đỉnh tương ứng trong mảng colors*/
	{
		vec4 u = vertices[b] - vertices[a];
		vec4 v = vertices[c] - vertices[b];
		vec3 normal = normalize(cross(u, v));

		normals[Index] = normal; colors[Index] = vertex_colors[a]; points[Index] = vertices[a]; Index++;
		normals[Index] = normal; colors[Index] = vertex_colors[a]; points[Index] = vertices[b]; Index++;
		normals[Index] = normal; colors[Index] = vertex_colors[a]; points[Index] = vertices[c]; Index++;
		normals[Index] = normal; colors[Index] = vertex_colors[a]; points[Index] = vertices[a]; Index++;
		normals[Index] = normal; colors[Index] = vertex_colors[a]; points[Index] = vertices[c]; Index++;
		normals[Index] = normal; colors[Index] = vertex_colors[a]; points[Index] = vertices[d]; Index++;
	}
	void makeColorCube(void)  /* Sinh ra 12 tam giác: 36 đỉnh, 36 màu*/

	{
		quad(1, 0, 3, 2);
		quad(2, 3, 7, 6);
		quad(3, 0, 4, 7);
		quad(6, 5, 1, 2);
		quad(4, 5, 6, 7);
		quad(5, 4, 0, 1);
	}
	void generateGeometry( void )
	{
		initCube();
		makeColorCube();
	}


	void initGPUBuffers( void )
	{
		// Tạo một VAO - vertex array object
		GLuint vao;
		glGenVertexArrays( 1, &vao );     
		glBindVertexArray( vao );

		// Tạo và khởi tạo một buffer object
		GLuint buffer;
		glGenBuffers( 1, &buffer );
		glBindBuffer( GL_ARRAY_BUFFER, buffer );
		glBufferData(GL_ARRAY_BUFFER, sizeof(points) + sizeof(colors) + sizeof(normals), NULL, GL_STATIC_DRAW);

		glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(points), points);
		glBufferSubData(GL_ARRAY_BUFFER, sizeof(points), sizeof(colors), colors); 
		glBufferSubData(GL_ARRAY_BUFFER, sizeof(points) + sizeof(colors), sizeof(normals), normals);

	}


	void shaderSetup( void )
	{
		// Nạp các shader và sử dụng chương trình shader
		program = InitShader( "vshader1.glsl", "fshader1.glsl" );   // hàm InitShader khai báo trong Angel.h
		glUseProgram( program );

		// Khởi tạo thuộc tính vị trí đỉnh từ vertex shader
		GLuint loc_vPosition = glGetAttribLocation( program, "vPosition" );
		glEnableVertexAttribArray( loc_vPosition );
		glVertexAttribPointer(loc_vPosition, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0) );

		GLuint loc_vColor = glGetAttribLocation(program, "vColor");
		glEnableVertexAttribArray(loc_vColor);
		glVertexAttribPointer(loc_vColor, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(sizeof(points)));

		GLuint loc_vNormal = glGetAttribLocation(program, "vNormal");
		glEnableVertexAttribArray(loc_vNormal);
		glVertexAttribPointer(loc_vNormal, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(sizeof(points) + sizeof(colors)));

		model_loc = glGetUniformLocation(program, "Model");
		projection_loc = glGetUniformLocation(program, "Projection");
		view_loc = glGetUniformLocation(program, "View");

		glEnable(GL_DEPTH_TEST);
		glClearColor( 1.0, 1.0, 1.0, 1.0 );        /* Thiết lập màu trắng là màu xóa màn hình*/
	}

	void paintColor(GLfloat a, GLfloat b, GLfloat c) {
		/* Khởi tạo các tham số chiếu sáng - tô bóng*/
		point4 light_position(0.0, 1.9, 0.0, 0.0);
		color4 light_ambient(0.2, 0.2, 0.2, 1.0);
		color4 light_diffuse(mauAnhSang, mauAnhSang, mauAnhSang, 1.0); //màu ánh sáng
		color4 light_specular(0.0, 0.0, 0.0, 1.0);

		color4 material_ambient(1.0, 0.0, 1.0, 1.0);
		color4 material_diffuse(a / 255.0, b / 255.0, c / 255.0, 1.0);  //màu bóng
		color4 material_specular(1.0, 1.0, 1.0, 1.0);
		float material_shininess = 100.0;

		color4 ambient_product = light_ambient * material_ambient;
		color4 diffuse_product = light_diffuse * material_diffuse;
		color4 specular_product = light_specular * material_specular;

		glUniform4fv(glGetUniformLocation(program, "AmbientProduct"), 1, ambient_product);
		glUniform4fv(glGetUniformLocation(program, "DiffuseProduct"), 1, diffuse_product);
		glUniform4fv(glGetUniformLocation(program, "SpecularProduct"), 1, specular_product);
		glUniform4fv(glGetUniformLocation(program, "LightPosition"), 1, light_position);
		glUniform1f(glGetUniformLocation(program, "Shininess"), material_shininess);
	}

	#pragma region
	void VeHinhLapPhuong(mat4 instance, mat4 matrix)
	{
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model * matrix * instance);
		glDrawArrays(GL_TRIANGLES, 0, soDinhHLP);    /*Vẽ các tam giác*/
	}
	void VeHinhTru(mat4 instance, mat4 matrix)
	{
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model * matrix * instance);
		glDrawArrays(GL_TRIANGLES, soDinhHLP, soDinhHinhTru);    /*Vẽ các tam giác*/
	}
	void VeHinhCau(mat4 instance, mat4 matrix) {
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model * matrix * instance);
		glDrawArrays(GL_TRIANGLES, soDinhHLP + soDinhHinhTru, soDinhCau);    /*Vẽ các tam giác*/
	}

	#pragma endregion Hàm sẵn

	#pragma region
	GLfloat door[2] = { 0,0 }, theta_model[3] = { 0,0,0 }, namcua[] = { 0,0 };
	GLfloat phi1 = 0;
	GLfloat tuQuay = 0;
	GLfloat theTa1[] = { 0,0,0 };
	mat4 cuatrai;
	mat4 cuaphai;
	mat4 instance;
	mat4 tempModel;
	mat4 model_tu_do;
	mat4 model_quat;


	#pragma endregion 

	/////////////////////////////////////////////////////////////////////////////////////////////
	//bat dau ve ve hinh o day nho ghi ten vao 
	//tang huu huy 

	void TuongBaoQuanh() {
		//Floor
		instance = Translate(0.0f, -1.51f, 0.0f) * Scale(6.04f, 0.02f, 8.04f);
		VeHinhLapPhuong(instance, mat4());
		//Ceiling

		instance = Translate(0.0f, 1.51f, 0.0f) * Scale(6.04f, 0.02f, 8.04f);
		VeHinhLapPhuong(instance, mat4());
		//BackWall

		instance = Translate(0.0f, 0.0f, 4.01f) * Scale(6.0f, 3.0f, 0.02f);
		VeHinhLapPhuong(instance, mat4());
		//RightWall

		instance = Translate(3.01f, 0, -3.45f) * Scale(0.02f, 3.0f, 1.1f);
		VeHinhLapPhuong(instance, mat4());

		instance = Translate(3.01f, 1.0f, -2.1f) * Scale(0.02f, 1.0f, 1.6f);
		VeHinhLapPhuong(instance, mat4());

		instance = Translate(3.01f, 0.0f, 1.35f) * Scale(0.02f, 3.0f, 5.3f);
		VeHinhLapPhuong(instance, mat4());

		//LeftWall 
		paintColor(200, 227, 48);
		instance = Translate(-3.01f, 0.0f, 0.0f) * Scale(0.02f, 3.0f, 8.0f);
		VeHinhLapPhuong(instance, mat4());
	}

	void cuaRaVao() 
	{
		instance = Translate(-0.375f, 0.0f, 0.0f) * Scale(0.05f, 1.9f, 0.02f);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.375f, 0.0f, 0.0f) * Scale(0.05f, 1.9f, 0.02f);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.0f, 0.975f, 0.0f) * Scale(0.8f, 0.05f, 0.02f);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.0f, -0.975f, 0.0f) * Scale(0.8f, 0.05f, 0.02f);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.0f, 0.0f, 0.0f) * Scale(0.8f, 0.1f, 0.02f);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.0f, -0.5f, 0.0f) * Scale(0.7f, 0.9f, 0.005f);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.0f, 0.5f, 0.0f) * Scale(0.7f, 0.9f, 0.005f);
		VeHinhLapPhuong(instance, mat4());

	}

	void tayNam() {
		mat4 instance = Translate(0.35f, 0.0f, 0.02f) * Scale(0.1f, 0.05f, 0.02f);
		VeHinhLapPhuong(instance, mat4());
	}

	void cua() {
		cuaRaVao();
		paintColor(0, 255, 0);
		tayNam();
	}

	void Vekhungnha() {
		tempModel = RotateY(theta_model[0]) * RotateX(theta_model[1]) * RotateZ(theta_model[2]) * RotateY(180);
		model = tempModel;
		paintColor(200, 227, 48);
		TuongBaoQuanh();
		model = tempModel * cuatrai * Translate(3.01f, -0.5f, -2.9f) * RotateY(door[0]) * Translate(0.4f, 0.0f, 0.0f);
		paintColor(255, 0, 0);
		cuaRaVao();
		model = model * cuatrai * Translate(0.32f, 0.0f, 0.0f) * Translate(-0.1f, 0.0f, 0.0f);

		model = tempModel * cuaphai * Translate(3.01f, -0.5f, -1.3f) * RotateY(door[1]) * Translate(0.4f, 0.0f, 0.0f);
		cua();
		model = model * cuaphai * Translate(0.32f, 0.0f, 0.0f) * Translate(-0.1f, 0.0f, 0.0f) * RotateX(180);

	}


	// Tủ đồ 
	//GLfloat theta5[] = { 0,0 };
	void thanTu(GLfloat x, GLfloat y, GLfloat z) {
		mat4 change = Translate(x, y, z) * Scale(0.03, 1.2, 1.6);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_tu_do * change);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}
	void thanhTu(GLfloat x, GLfloat y, GLfloat z) {
		mat4 change = Translate(x, y, z) * Scale(0.37, 1.2, 0.02);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_tu_do * change);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}
	void nganTu(GLfloat x, GLfloat y, GLfloat z) {
		mat4 change = Translate(x, y, z) * Scale(0.37, 0.03, 1.56);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_tu_do * change);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}
	void thanhNganDoc(GLfloat x, GLfloat y, GLfloat z) {
		mat4 change = Translate(x, y, z) * Scale(0.37, 0.8, 0.02);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_tu_do * change);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	void tuDo(GLfloat w, GLfloat e, GLfloat r, GLfloat a, GLfloat b, GLfloat c, float Sx, float Sy, float Sz)
	{
		paintColor(160, 82, 45);
		model_tu_do = tempModel * Translate(w, e, r) * Scale(Sx, Sy, Sz) * RotateX(a) * RotateY(b) * RotateZ(c);
		thanTu(0.215, 0, 0);
		paintColor(193, 72, 232);
		thanhTu(0.015, 0, 0.785);
		thanhTu(0.015, 0, -0.785);

		thanhNganDoc(0.015, -0.2, 0.27);
		thanhNganDoc(0.015, -0.2, -0.27);

		paintColor(193, 72, 232);
		nganTu(0.015, 0.585, 0);
		nganTu(0.015, -0.585, 0);
		nganTu(0.015, 0.215, 0);
	}

	//quat tran

	void hinhTron() {
		for (float i = 0; i < 360; i++) {
			mat4 a = RotateY(i) * Scale(0.1f, 0.05f, 0.1f);
			glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quat * a);
			glDrawArrays(GL_TRIANGLES, 0, NumPoints);
		}
	}
	void CacBoPhanQuat(float Tx, float Ty, float Tz, float Sx, float Sy, float Sz, float Ry) {
		mat4 a = Translate(Tx, Ty, Tz) * RotateY(Ry) * Scale(Sx, Sy, Sz);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quat * a);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

	}

	void quat()
	{

		model_quat = tempModel * Translate(0, 0.8, -2.0) * Scale(2.3, 2.3, 2.3) * Translate(theTa1[0], theTa1[1], theTa1[2]) ;

		paintColor(103, 230, 0);
		CacBoPhanQuat(0, 0.15, 0, 0.03, 0.3, 0.03, 0); // trụ quạt

		model_quat *= RotateY(phi1) * RotateY(tuQuay);
		paintColor(103, 0, 230);
		hinhTron();

		paintColor(255, 255, 0); 
		CacBoPhanQuat(0, 0, 0, 0.6, 0.01, 0.05, 10); //cánh quạt 1
		CacBoPhanQuat(0, 0, 0, 0.6, 0.01, 0.05, 100);  // cánh quạt 2
	}

	void quayOy() {
		tuQuay += 0.2;
		if (tuQuay > 360) {
			tuQuay = -360;
		}
		glutPostRedisplay();
	}

	// Phan ve hinh chung o day nhe' 
	void veHinh() {

		//  vẽ cái tủ
		tuDo(-0.61, -0.3, 3.32, 0, -90, 0, 3, 2, 3); 
		//quat tran 
		quat();

	}

		
	#pragma region 
	float DEGtoRAD(float k) {
		return k * dr;
	}

	vec4 eye = vec4(0, 0, 8, 1);
	vec4 at = vec4(0, 0, -1, 1) + eye;
	vec4 up = vec4(0, 1, 0, 1);
	// Các tham số cho projection
	GLfloat l = -0.01, r = 0.01;
	GLfloat b = -0.01, t = 0.01;
	GLfloat zn = 0.03, zf = 10;

	#pragma endregion khai báo eye 

	mat4 test;
	void vieww() {

		mat4 v = RotateX(QuayCamera[3]) * RotateY(QuayCamera[4]) * Translate(QuayCamera[0], QuayCamera[1], QuayCamera[2]) * LookAt(eye, at, up);
		//mat4 v = LookAt(eye, at, up);
		glUniformMatrix4fv(view_loc, 1, GL_TRUE, v);
		mat4 p = Frustum(l, r, b, t, zn, zf);
		glUniformMatrix4fv(projection_loc, 1, GL_TRUE, p);
		glViewport(0, 0, 1000, 1000);
		glutPostRedisplay();
	}

	void display( void )
	{
	
		glClear( GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT );     
		vieww();
		Vekhungnha();
		veHinh();
		glutSwapBuffers();									   
	}


	////////////////////////////////////////////////////////////////////////////////////////////////
	// CHO NAY CUNG DUNG CHUNG NEN HAY NHIN NGUOI TRUOC DE KHONG TRUNG NUT 
	// CHON 1 VUNG CHU DUNG CHON LUNG TUNG NHE

	void keyboard(unsigned char key, int x, int y)
	{
		switch (key) {

			//tong the
		case '1':
			theta_model[0] -= 5;
			glutPostRedisplay();
			break;
		case '2':
			theta_model[0] += 5;
			glutPostRedisplay();
			break;
		case '3':
			theta_model[1] -= 5;
			glutPostRedisplay();
			break;
		case '4':
			theta_model[1] += 5;
			glutPostRedisplay();
			break;
		case '5':
			theta_model[2] -= 5;
			glutPostRedisplay();
			break;
		case '6':
			theta_model[2] += 5;
			glutPostRedisplay();
			break;

			// cua ra vao
		case 'z':
			door[0] += 5;
			if (door[0] >= 80) door[0] = 80;
			glutPostRedisplay();
			break;
		case 'Z':
			door[0] -= 5;
			if (door[0] <= -90) door[0] = -90;
			glutPostRedisplay();
			break;
		case 'x':
			door[1] -= 5;
			if (door[1] <= -80) door[1] = -80;
			glutPostRedisplay();
			break;
		case 'X':
			door[1] += 5;
			if (door[1] >= 90) door[1] = 90;
			glutPostRedisplay();
			break;


			//camera 
		case 'w':
			QuayCamera[2] += 10 * 0.1;
			break;
		case 's':
			QuayCamera[2] -= 10 * 0.1;
			break;
		case 'd':
			QuayCamera[0] -= 10 * 0.1;
			break;
		case 'a':
			QuayCamera[0] += 10 * 0.1;
			break;
		case 'g':
			QuayCamera[4] += 10 * 0.1;
			break;
		case 'f':
			QuayCamera[4] -= 10 * 0.1;
			break;
		case 't':
			QuayCamera[3] += 10 * 0.1;

			if (QuayCamera[3] >= 90) QuayCamera[3] = 90;
			break;
		case 'r':
			QuayCamera[3] -= 10 * 0.1;
			if (QuayCamera[3] <= -90) QuayCamera[3] = -90;
			break;

			// quat tran: 
		case'A':
			theTa1[0] += 0.1;
			glutPostRedisplay();
			break;
		case 'D':
			theTa1[0] -= 0.1;
			glutPostRedisplay();
			break;
		case'W':
			theTa1[2] += 0.1;
			glutPostRedisplay();
			break;
		case 'S':
			theTa1[2] -= 0.1;
			glutPostRedisplay();
			break;

		case '7':
			glutIdleFunc(NULL);
			break;
		case '8':
			phi1 += 10;
			if (phi1 > 360)
				phi1 = 0;
			glutPostRedisplay();
			break;
		case '9':
			phi1 += 20;
			if (phi1 > 360)
				phi1 = 0;
			glutPostRedisplay();
			break;
		case 'q':
			phi1 -= 10;
			if (phi1 > 360)
				phi1 = 0;
			glutPostRedisplay();
			break;
		}

	}
	#pragma endregion Keyboard  


	int main(int argc, char** argv)
	{
		// main function: program starts here
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glutInit(&argc, argv);
		glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
		glutInitWindowSize(1000, 900);
		glutInitWindowPosition(300, 0);
		glutCreateWindow("CUA HANG BAN QUAT");

		glewInit();

		generateGeometry();
		initGPUBuffers();
		shaderSetup();

		glutDisplayFunc(display);
		glutKeyboardFunc(keyboard);
		glutIdleFunc(quayOy);

		glutMainLoop();
	}
