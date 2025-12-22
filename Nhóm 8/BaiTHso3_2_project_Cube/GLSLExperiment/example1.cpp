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
	bool denOn = true;
	float denSave = 1.0f;   // nhớ mức sáng trước khi tắt
	// ===== di chuyển CHỈ 1 quạt đứng =====
	GLfloat fanMoveX = 0.0f;   // trái/phải
	GLfloat fanMoveZ = 0.0f;   // lại gần/ra xa
	GLfloat fanStep = 0.10f;  // bước di chuyển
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
	GLfloat tuQuay = 0, tuQuayQuatTreoTuong = 0;
	GLfloat tayNamQuay = 0;
	GLfloat theTa1[] = { 0,0,0 };
	GLfloat theTa2[] = { 0,0,0 };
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
		instance = Translate(-0.375, 0.0, 0.0) * Scale(0.05, 1.9, 0.02);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.375, 0.0, 0.0) * Scale(0.05, 1.9, 0.02);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.0, 0.975, 0.0) * Scale(0.8, 0.05, 0.02);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.0, -0.975, 0.0) * Scale(0.8, 0.05, 0.02);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.0, 0.0, 0.0) * Scale(0.8, 0.1, 0.02);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.0, -0.5, 0.0) * Scale(0.7, 0.9, 0.005);
		VeHinhLapPhuong(instance, mat4());
		instance = Translate(0.0, 0.5, 0.0) * Scale(0.7, 0.9, 0.005);
		VeHinhLapPhuong(instance, mat4());

	}

	void tayNam() {
		mat4 instance = Translate(0.35 , 0 , 0.02 ) * Scale(0.08, 0.02, 0.02) * Translate(theTa2[0], theTa2[1], theTa2[2]) * RotateZ(tayNamQuay);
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
		model = tempModel * cuatrai * Translate(3.01, -0.5, -2.9) * RotateY(door[0]) * Translate(0.4, 0.0, 0.0);
		paintColor(255, 0, 0);
		cuaRaVao();
		model = tempModel * cuaphai * Translate(3.01, -0.5, -1.3) * RotateY(door[1]) * Translate(0.4, 0.0, 0.0);
		cua();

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

	void phanQuay() {
		paintColor(103, 0, 230);
		hinhTron();

		paintColor(255, 255, 0);
		CacBoPhanQuat(0, 0, 0, 0.6, 0.01, 0.05, 10); //cánh quạt 1
		CacBoPhanQuat(0, 0, 0, 0.6, 0.01, 0.05, 100);  // cánh quạt 2
	}
	void quat()
	{

		model_quat = tempModel * Translate(0, 0.8, -2.0) * Scale(2.3, 2.3, 2.3) * Translate(theTa1[0], theTa1[1], theTa1[2]) ;

		paintColor(103, 230, 0);
		CacBoPhanQuat(0, 0.15, 0, 0.03, 0.3, 0.03, 0); // trụ quạt

		model_quat *= RotateY(phi1) * RotateY(tuQuay);
		phanQuay();
	}

	void quayOy() {
		tuQuay += 0.5;
		if (tuQuay > 360) {
			tuQuay = -360;
		}
		glutPostRedisplay();
	}

	void xoayCuaTrai() {
		door[1] += 5;
		if (door[1] >= 90) door[1] = 90;
		glutPostRedisplay();
	}

	void xoayCuaPhai() {
		door[0] -= 5;
		if (door[0] <= -90) door[0] = -90;
		glutPostRedisplay();
	}

	void moCua() {
		door[1] -= 5;
		if (door[1] <= -80) door[1] = -80;
		
		
		door[0] += 5;
		if (door[0] >= 80) door[0] = 80;
		glutPostRedisplay();
	

	}

	void diChuyenCua(int button,int state,int x,int y) {
		switch(button){
		case GLUT_LEFT_BUTTON:
			if (state == GLUT_DOWN)
				glutIdleFunc(xoayCuaTrai);
			break;
		case GLUT_RIGHT_BUTTON:
			if (state == GLUT_DOWN)
				glutIdleFunc(xoayCuaPhai);
			break;
		case GLUT_MIDDLE_BUTTON:
			if (state == GLUT_DOWN)
				glutIdleFunc(moCua);
			break;
		default:
			break;
		}
	}


	/////////////////////////////////////////////////////////////////
	// vu tuan an 


	//Người
	mat4 ModelNguoi; 
	void setColor(float r, float g, float b)
	{
		paintColor(r * 255, g * 255, b * 255);
	}
	void mat(float x)
	{
		mat4 ins = Translate(x, 0.58f, 0.115f) * Scale(0.03f, 0.03f, 0.02f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelNguoi * ins);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}
	void dau()
	{
		mat4 ins = Translate(0.0f, 0.55f, 0.0f) * Scale(0.22f, 0.22f, 0.22f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelNguoi * ins);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}
	void co() {
		mat4 ins = Translate(0.0f, 0.42f, 0.0f) * Scale(0.1f, 0.1f, 0.1f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelNguoi * ins);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}
	void than()
	{
		mat4 ins = Scale(0.43f, 0.78f, 0.2f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelNguoi * ins);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}
	void tayTrai()
	{
		mat4 ins = Translate(-0.28f, 0.05f, 0.0f) * Scale(0.12f, 0.7f, 0.12f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelNguoi * ins);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	void tayPhai()
	{
		mat4 ins = Translate(0.28f, 0.05f, 0.0f) * Scale(0.12f, 0.7f, 0.12f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelNguoi * ins);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}
	void chanTrai()
	{
		mat4 ins = Translate(-0.12f, -0.775f, 0.0f) * Scale(0.14f, 0.85f, 0.14f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelNguoi * ins);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	void chanPhai()
	{
		mat4 ins = Translate(0.12f, -0.775f, 0.0f) * Scale(0.14f, 0.85f, 0.14f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelNguoi * ins);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	GLfloat GocQuayNguoi = 240, Buoc[] = { 0,0,0 }, GocQuayDau = 20;
	void phanThan() {
		setColor(0.0f, 0.5f, 0.8f); // Màu cho áo
		than();
		setColor(1.0f, 0.8f, 0.6f); // Màu da cho tay
		tayTrai();
		tayPhai();
		setColor(0.2f, 0.2f, 0.2f); // Màu cho quần
		chanTrai();
		chanPhai();
	}
	void phanDau() {
		dau();
		co();
		setColor(0, 0, 0);//mắt đen
		mat(0.05);
		mat(-0.05);
	}
	void nguoi(float x, float y, float z)
	{
		ModelNguoi = ModelNguoi * RotateY(GocQuayDau);
		setColor(1.0f, 0.8f, 0.6f); // Màu da
		phanDau();
		ModelNguoi = tempModel * Translate(x, y, z) * Translate(Buoc[0], Buoc[1], Buoc[2]) * RotateY(GocQuayNguoi) * Scale(0.9,0.9,0.9);
		phanThan();
	}

	void tien(int x) {
		Buoc[0] -= 0.1;
		glutTimerFunc(10000, tien, 0);
	}


	// 1. Vẽ Chậu cây (Hình hộp)
	mat4 CayBich;
	void chauCay()
	{
		setColor(0.8f, 0.4f, 0.1f); // Màu cam đất nung
		mat4 instance = Translate(0.0f, 0.2f, 0.0f) * Scale(0.5f, 0.4f, 0.5f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, CayBich * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	void thanCay()
	{
		setColor(0.55f, 0.27f, 0.07f); 
		mat4 instance = Translate(0.0f, 0.8f, 0.0f) * Scale(0.12f, 0.8f, 0.12f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, CayBich * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}


	void tanCay(int tang, float yPos)
	{
		setColor(0.0f, 0.8f, 0.0f); // Xanh lá
		float size = tang * 0.25f; // Hệ số độ rộng tán
		float height = 0.4f;       // Chiều cao mỗi tầng lá

		mat4 instance = Translate(0.0f, yPos, 0.0f) * Scale(size, height, size);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, CayBich * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	
	GLfloat GocQuayCay = 0, diChuyen[] = { 0,0,0 };
	void caiCay() {
		thanCay();
		tanCay(3, 1.2f);
		tanCay(2, 1.5f);
		tanCay(1, 1.8f);
	}
	void Cay(float x, float y, float z)
	{
		CayBich = tempModel * Translate(x, y, z) * Translate(diChuyen[0], diChuyen[1], diChuyen[2]);
		chauCay();
		CayBich = CayBich * RotateY(GocQuayCay);
		caiCay();
	}


	////////////////////////////////////////////
	// bui duc hiep 

// ---- GLOBAL cho quạt đứng (đặt ở vùng global) ----
	mat4    model_quatDung;        // gốc quạt đứng
	mat4    model_quatDung_head;   // gốc cụm đầu quạt (pivot)
	GLfloat phiDung = 0.0f;        // để 0 => đầu đứng im (không lắc)

	// ---- Setup pivot đầu quạt (không quay theo tuQuay) ----
	void setupHeadQuatDung()
	{
		model_quatDung_head = model_quatDung
			* Translate(0.0f, 0.92f, -0.10f)   // vị trí đầu quạt trên trụ
			* RotateY(phiDung);               // nếu muốn lắc đầu thì thay phiDung
	}

	// ---- Vòng lồng: nhiều thanh nhỏ tạo vòng tròn ----
	void vongLongQuatDung(float radius, float zOffset,
		float thickness = 0.025f, float height = 0.020f, int stepDeg = 10)
	{
		for (int i = 0; i < 360; i += stepDeg)
		{
			mat4 instance =
				Translate(0.0f, 0.0f, zOffset) *
				RotateZ((GLfloat)i) *
				Translate(radius, 0.0f, 0.0f) *
				Scale(thickness, height, thickness);

			glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quatDung_head * instance);
			glDrawArrays(GL_TRIANGLES, 0, NumPoints);
		}
	}

	// ======================= PHẦN TĨNH =======================

	// ĐẾ
	void deQuatDung_Tinh()
	{
		paintColor(60, 60, 60);
		mat4 instance = Translate(0.0f, 0.03f, 0.0f) * Scale(0.50f, 0.05f, 0.50f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quatDung * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		// chân đế (tùy chọn, nhìn chắc hơn)
		paintColor(80, 80, 80);
		instance = Translate(0.0f, 0.01f, 0.0f) * Scale(0.65f, 0.02f, 0.12f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quatDung * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		instance = Translate(0.0f, 0.01f, 0.0f) * RotateY(90.0f) * Scale(0.65f, 0.02f, 0.12f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quatDung * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	// TRỤ
	void truQuatDung_Tinh()
	{
		paintColor(210, 210, 210);
		mat4 instance = Translate(0.0f, 0.42f, 0.0f) * Scale(0.06f, 0.78f, 0.06f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quatDung * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	// CỔ (khớp nối)
	void coQuatDung_Tinh()
	{
		paintColor(160, 160, 160);
		mat4 instance = Translate(0.0f, 0.85f, 0.02f) * Scale(0.10f, 0.08f, 0.16f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quatDung * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	// MOTOR + LỒNG (TĨNH)
	void dauQuatDung_Tinh()
	{
		setupHeadQuatDung();

		// motor (khối giữa)
		paintColor(120, 120, 120);
		mat4 instance = Scale(0.14f, 0.14f, 0.14f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quatDung_head * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		// lồng: 2 vòng trước/sau
		paintColor(30, 30, 30);
		float R = 0.23f;
		vongLongQuatDung(R, 0.055f, 0.025f, 0.020f, 10);
		vongLongQuatDung(R, -0.055f, 0.025f, 0.020f, 10);

		// nan lồng
		for (int a = 0; a < 180; a += 30)
		{
			mat4 bar = RotateZ((GLfloat)a) * Scale(0.46f, 0.015f, 0.015f);
			glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quatDung_head * bar);
			glDrawArrays(GL_TRIANGLES, 0, NumPoints);
		}
	}

	// Gom TĨNH
	void quatDung_Tinh()
	{
		deQuatDung_Tinh();
		truQuatDung_Tinh();
		coQuatDung_Tinh();
		dauQuatDung_Tinh();   // motor + lồng tĩnh
	}

	// ======================= PHẦN ĐỘNG (CHỈ CÁNH) =======================
	void canhQuatDung_Dong()
	{
		setupHeadQuatDung();

		paintColor(255, 255, 0);
		mat4 spin = RotateZ(tuQuay);

		// CÁNH NGẮN LẠI (bạn có thể chỉnh tiếp nếu muốn)
		mat4 canh1 = spin * RotateZ(0.0f) * Translate(0.12f, 0.0f, 0.0f) * Scale(0.20f, 0.03f, 0.02f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quatDung_head * canh1);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		mat4 canh2 = spin * RotateZ(120.0f) * Translate(0.12f, 0.0f, 0.0f) * Scale(0.20f, 0.03f, 0.02f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quatDung_head * canh2);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		mat4 canh3 = spin * RotateZ(240.0f) * Translate(0.12f, 0.0f, 0.0f) * Scale(0.20f, 0.03f, 0.02f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quatDung_head * canh3);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	void quatDung_Dong()
	{
		// ĐỘNG chỉ gọi cánh
		canhQuatDung_Dong();
	}

	// ======================= HÀM GỌI QUẠT ĐỨNG =======================
	void quatDung(float x, float z, float scaleFan = 1.0f)
	{
		// đặt quạt đứng theo world (sàn y ~ -1.50)
		model_quatDung = tempModel * Translate(x, -1.50f, z) * Scale(scaleFan, scaleFan, scaleFan);

		quatDung_Tinh();  // phần tĩnh
		quatDung_Dong();  // phần động (chỉ cánh)
	}

	// ================== ĐÈN TRẦN (bóng + đế) ==================
	void denTran(float x, float z)
	{
		model = tempModel; // để đèn không bị ảnh hưởng bởi model đang dùng ở chỗ khác

		// đế bám trần
		paintColor(160, 160, 160);
		instance = Translate(x, 1.49f, z) * Scale(0.12f, 0.02f, 0.12f);
		VeHinhLapPhuong(instance, mat4());

		// bóng đèn
		paintColor(255, 255, 220);
		instance = Translate(x, 1.43f, z) * Scale(0.16f, 0.16f, 0.16f);
		VeHinhLapPhuong(instance, mat4());
	}


	//---------------------------------------------------------------------------
//Nhâm Gia Chiến
// --- BIẾN ĐIỀU KHIỂN BÀN, GHẾ, Máy Tính  ---
// 1. Tọa độ và góc quay của Ghế
	GLfloat posGhe[3] = { -0.8 , 0 , -0.6 };
	GLfloat rotateGhe = -90;

	// 2. Tọa độ của Bàn
	GLfloat posBan[3] = { -1.6, -1.5 , -2  };
	GLfloat rotateBan = -90;

	mat4 ModelRieng; // Biến tạm dùng cho các object này

	// 1. HÀM VẼ CÁI BÀN (Chỉ gỗ)
	void VeCaiBan() {
		// Lấy vị trí từ biến posBan
		ModelRieng = tempModel * Translate(posBan[0], posBan[1], posBan[2]) * RotateY(rotateBan);

		paintColor(139, 69, 19); // Nâu đậm

		// 1. MẶT BÀN (Dài 1.8)
		mat4 instance = Translate(0.0f, 0.75f, 0.0f) * Scale(1.8f, 0.05f, 0.7f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		// --- SỬA LẠI: ĐẨY CHÂN VÀO TRONG (-0.85f) ---
		paintColor(139, 69, 19);

		// Chân sau
		instance = Translate(-0.85f, 0.375f, -0.3f) * Scale(0.05f, 0.75f, 0.05f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		// Chân trước
		instance = Translate(-0.85f, 0.375f, 0.3f) * Scale(0.05f, 0.75f, 0.05f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		// Hộc tủ
		paintColor(160, 82, 45);
		instance = Translate(0.7f, 0.35f, 0.0f) * Scale(0.35f, 0.7f, 0.65f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	// 2. HÀM VẼ MÁY TÍNH (Đã đổi vị trí Case và Màn)
	GLfloat posMayTinh[3] = { 0.0f, 0.0f, 0.0f };
	GLfloat rotateMayTinh = 0.0f;

	void VeMayTinh() {
		// Thứ tự: Bàn (Vị trí + Xoay) -> Máy tính (Vị trí trên bàn) -> Máy tính (Xoay tại chỗ)
		ModelRieng = tempModel * Translate(posBan[0], posBan[1], posBan[2])
			* RotateY(rotateBan)
			* Translate(posMayTinh[0], posMayTinh[1], posMayTinh[2])
			* RotateY(rotateMayTinh); // <--- THÊM DÒNG NÀY

		float yBan = 0.775f;

		// (Phần dưới giữ nguyên không đổi)
		// --- 1. CASE MÁY TÍNH ---
		paintColor(20, 20, 20);
		mat4 instance = Translate(0.6f, yBan + 0.25f, -0.1f) * Scale(0.22f, 0.5f, 0.45f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		// --- 2. MÀN HÌNH & PHÍM ---
		float xManHinh = -0.2f;

		paintColor(10, 10, 10);
		instance = Translate(xManHinh, yBan + 0.01f, -0.1f) * Scale(0.2f, 0.02f, 0.15f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		instance = Translate(xManHinh, yBan + 0.3f, -0.12f) * Scale(0.8f, 0.45f, 0.03f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		instance = Translate(xManHinh, yBan + 0.01f, 0.15f) * Scale(0.5f, 0.02f, 0.15f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	// 3. HÀM VẼ GHẾ 
	void VeCaiGhe() {
		ModelRieng = tempModel * Translate(posBan[0] + posGhe[0], posBan[1] + posGhe[1], posBan[2] + posGhe[2]) * RotateY(rotateGhe);

		// Vẽ các bộ phận ghế (Copy code cũ vào đây nhưng thay ModelBanGhe bằng ModelRieng)
		paintColor(50, 50, 50); // Đệm
		mat4 instance = Translate(0.0f, 0.45f, 0.0f) * Scale(0.5f, 0.08f, 0.5f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		paintColor(20, 20, 20); // Chân
		instance = Translate(0.0f, 0.25f, 0.0f) * Scale(0.05f, 0.4f, 0.05f); // Trục
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		instance = Translate(0.0f, 0.05f, 0.0f) * Scale(0.6f, 0.05f, 0.05f); // Chân ngang
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		instance = Translate(0.0f, 0.05f, 0.0f) *RotateY(90)* Scale(0.4f, 0.05f, 0.05f); // Chân ngang
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);

		// Tựa lưng
		paintColor(50, 50, 50);
		instance = Translate(0.0f, 0.75f, 0.23f) * Scale(0.5f, 0.6f, 0.05f);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, ModelRieng * instance);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}
	//---------------------------------------------------------------------------


	// VU ANH TU
	//	============ QUẠT TREO TƯỜNG ============

	mat4 model_nan_quat_1, model_nan_quat_2, model_nan_quat_3, model_nan_quat_4;
	mat4 model_khop_quat;
	mat4 model_quat_treo_tuong;
	GLfloat gocQuayQuatTreoTuong = 0;
	GLfloat gocQuayTuocNang = 0;
	int borderCount = 0;

	double get_ellipse_radius(double a, double b, double theta_deg) {	// Tính khoảng cách để vẽ hình Ellipse (Nan lồng quạt)
		double theta_rad = theta_deg * (M_PI / 180.0);
		double cos_t = cos(theta_rad);
		double sin_t = sin(theta_rad);
		double numerator = a * b;
		double denominator = sqrt(pow(b * cos_t, 2) + pow(a * sin_t, 2));

		return numerator / denominator;
	}
	void veBoPhanQuatTreoTuong(float Tx, float Ty, float Tz, float Sx, float Sy, float Sz, float Ry) {
		mat4 a = Translate(Tx, Ty, Tz) * RotateY(Ry) * Scale(Sx, Sy, Sz);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quat_treo_tuong * a);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}
	void truCanhQuat() {
		for (float i = 0; i < 360; i++) {
			mat4 a = RotateY(i) * Scale(0.03f, 0.02f, 0.03f);
			glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quat_treo_tuong * a);
			glDrawArrays(GL_TRIANGLES, 0, NumPoints);
		}
	}
	void canhQuat() {
		veBoPhanQuatTreoTuong(0, 0, 0, 0.3, 0.005, 0.05, gocQuayQuatTreoTuong); // cánh quạt 1
		veBoPhanQuatTreoTuong(0, 0, 0, 0.3, 0.005, 0.05, 90 + gocQuayQuatTreoTuong);  // cánh quạt 2
	}
	void khungLongQuat() {
		for (float i = 0; i < 360; i += 3) {
			mat4 a = RotateY(i) * Translate(0.168, 0, 0) * Scale(0.01, 0.01, 0.01);
			glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quat_treo_tuong * a);
			glDrawArrays(GL_TRIANGLES, 0, NumPoints);
		}
	}
	void veNanQuat(float Ry) {
		for (float i = 0; i < 360; i += 2) {
			mat4 a = RotateX(i) * Translate(0, 0, get_ellipse_radius(0.17, 0.08, i)) * Scale(0.005, 0.005, 0.005);
			glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quat_treo_tuong * RotateY(Ry) * a);
			glDrawArrays(GL_TRIANGLES, 0, NumPoints);
		}
	}
	void longQuat() {
		veNanQuat(0);
		veNanQuat(45);
		veNanQuat(90);
		veNanQuat(135);
		khungLongQuat();
	}
	void thanQuat() {
		veBoPhanQuatTreoTuong(0, 0.08, 0, 0.05, 0.01, 0.05, 0); // Tấm lót khớp nối với lồng quạt
		veBoPhanQuatTreoTuong(0, 0.13, 0.07, 0.05, 0.05, 0.15, 0); // Trụ chính

		// Khớp xoay
		model_khop_quat = Translate(0, 0.115, 0);
		for (float i = 0; i < 360; i++) {
			mat4 a = RotateX(i) * Scale(0.05f, 0.04f, 0.05f);
			glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_quat_treo_tuong * model_khop_quat * a);
			glDrawArrays(GL_TRIANGLES, 0, NumPoints);
		}
	}

	void quatTreoTuong(float Tx) {
		model_quat_treo_tuong = tempModel * Scale(1.7, 1.7, 1.7) * RotateX(90) * Translate(Tx, 1.7, -0.27) * RotateZ(gocQuayTuocNang);

		paintColor(103, 0, 230);
		truCanhQuat();
		thanQuat();

		paintColor(0, 255, 0);
		canhQuat();

		paintColor(255, 247, 0);
		longQuat();
	}

	//	============ VẼ ĐIỀU HOÀ ============
	mat4 model_dieu_hoa;
	GLfloat gocDaoLaGioDH = -45;

	void veBoPhanDieuHoa(float Tx, float Ty, float Tz, float Sx, float Sy, float Sz, float Rx) {
		mat4 a = Translate(Tx, Ty, Tz) * RotateX(Rx) * Scale(Sx, Sy, Sz);
		glUniformMatrix4fv(model_loc, 1, GL_TRUE, model_dieu_hoa * a);
		glDrawArrays(GL_TRIANGLES, 0, NumPoints);
	}

	void dieuHoa(float Tx, float Ty, float Tz, float Sx, float Sy, float Sz, float Ry) {
		model_dieu_hoa = tempModel * Translate(Tx, Ty, Tz) * Scale(Sx, Sy, Sz) * RotateY(Ry);

		paintColor(180, 180, 180);
		// Mặt trên
		veBoPhanDieuHoa(0, -0.15, 0, 0.64, 0.04, 0.3, 0);
		// Mặt dưới
		veBoPhanDieuHoa(0, 0.15, 0, 0.64, 0.04, 0.3, 0);
		// Mặt trái
		veBoPhanDieuHoa(-0.3, 0, 0, 0.04, 0.3, 0.3, 0);
		// Mặt phải
		veBoPhanDieuHoa(0.3, 0, 0, 0.04, 0.3, 0.3, 0);
		// Mặt sau
		veBoPhanDieuHoa(0, 0, 0.15, 0.6, 0.34, 0.04, 0);
		// Mặt trước
		veBoPhanDieuHoa(0, 0.09, -0.16, 0.64, 0.18, 0.03, 0);
		// Lá đảo gió
		veBoPhanDieuHoa(0, -0.04, -0.16, 0.55, 0.01, 0.05, gocDaoLaGioDH);
		veBoPhanDieuHoa(0, -0.09, -0.16, 0.55, 0.01, 0.05, gocDaoLaGioDH);
	}

	/////////////////////////////////////////////////////////
	// Phan ve hinh chung o day nhe' 
	void veHinh() {

		//  vẽ cái tủ
		tuDo(-0.61, -0.3, 3.32, 0, -90, 0, 3, 2, 3); 
		//quat tran 
		quat();
		// ve nguoi 
		nguoi(2.3f, -0.435f, -0.8f);
		// ve cai cay
		Cay(2.3f, -1.5f, 3.3f);
		//QUẠT ĐỨNG: 
		quatDung(-2.3f, 3.5f, 1.3f);
		quatDung(-0.6f, 3.5f, 1.3f);
		quatDung(1.0f - fanMoveX, 3.5f - fanMoveZ, 1.3f);

		//ĐÈN TRẦN:
		denTran(-1.6f, -2.2f);
		denTran(1.6f, -2.2f);
		denTran(-1.6f, 2.2f);
		denTran(1.6f, 2.2f);

		// Vẽ bàn
		VeCaiBan();   
		// Vẽ máy tính lên bàn
		VeMayTinh();  
		// Vẽ ghế (sẽ nhận lệnh từ phím u/U/y/Y)
		VeCaiGhe();   

		// Quạt treo tường
		quatTreoTuong(0.7);
		quatTreoTuong(0.2);
		quatTreoTuong(-0.3);
		quatTreoTuong(-0.8);
		quatTreoTuong(-1.3);

		// Điều hoà
		dieuHoa(-2.85, 0.8, -2, 1, 1, 2, -90);
		dieuHoa(-2.85, 0.8, 0.5, 1, 1, 2, -90);
		dieuHoa(2.85, 0.8, -0, 1, 1.3, 4, 90);
		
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
		

			// cua ra vao
		case 'x':
			tayNamQuay += 10;
			glutPostRedisplay();
			break;
		case 'z':
			tayNamQuay -= 10;
			glutPostRedisplay();
			break;
		case'X':	
			theTa2[1] += 1;
			glutPostRedisplay();
			break;
		case 'Z':
			theTa2[1] -= 1;
			glutPostRedisplay();
			break;


			//camera 
		case 'w':
			QuayCamera[2] += 10 * 0.1;
			glutPostRedisplay();
			break;
		case 's':
			QuayCamera[2] -= 10 * 0.1;
			glutPostRedisplay();
			break;
		case 'd':
			QuayCamera[0] -= 10 * 0.1;
			glutPostRedisplay();
			break;
		case 'a':
			QuayCamera[0] += 10 * 0.1;
			glutPostRedisplay();
			break;
		case 'g':
			QuayCamera[4] += 10 * 0.1;
			glutPostRedisplay();
			break;
		case 'f':
			QuayCamera[4] -= 10 * 0.1;
			glutPostRedisplay();
			break;
		case 't':
			QuayCamera[3] += 10 * 0.1;
			if (QuayCamera[3] >= 90) 
				QuayCamera[3] = 90;
			glutPostRedisplay();
			break;
		case 'r':
			QuayCamera[3] -= 10 * 0.1;
			if (QuayCamera[3] <= -90) 
				QuayCamera[3] = -90;
			glutPostRedisplay();
			break;

			// quat tran: 
		case'A':
			theTa1[0] += 0.1;
			if (theTa1[0] > 1)
				theTa1[0] = 1;
			glutPostRedisplay();
			break;
		case 'D':
			theTa1[0] -= 0.1;
			if (theTa1[0] < -1)
				theTa1[0] = -1;
			glutPostRedisplay();
			break;
		case'W':
			theTa1[2] += 0.1;
			if (theTa1[2] > 1.3)
				theTa1[2] = 1.3;
			glutPostRedisplay();
			break;
		case 'S':
			theTa1[2] -= 0.1;
			if (theTa1[2] < -0.8)
				theTa1[2] = -0.8;
			glutPostRedisplay();
			break;

		case '7':
			glutIdleFunc(NULL);
			break;
		case '0':
			glutIdleFunc(quayOy);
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


	     //Người
		case 'n': 
			GocQuayNguoi += 10;
			glutPostRedisplay();
			break;
		case 'N':
			GocQuayNguoi -= 10;
			glutPostRedisplay();
			break;
		case '5':
			GocQuayDau += 10;
			if (GocQuayDau > 90)
				GocQuayDau = 90;
			glutPostRedisplay();
			break;
		case '6':
			GocQuayDau -= 10;
			if (GocQuayDau < -90)
				GocQuayDau = -90;
			glutPostRedisplay();
			break;
		case 'v': 
			Buoc[0] += 0.1;
			glutPostRedisplay();
			break;
		case 'V':
			Buoc[0] -= 0.1;
			if (Buoc[0] < -4.8)
				Buoc[0] = -4.8;
			glutPostRedisplay();
			break;
		case 'm': 
			Buoc[2] += 0.1;
			if (Buoc[2] > 2.5)
				Buoc[2] = 2.5;
			glutPostRedisplay();
			break;
		case 'M':
			Buoc[2] -= 0.1;
			if (Buoc[2] < -2.5)
				Buoc[2] = -2.5;
			glutPostRedisplay();
			break;
	    
	    // cai cay
		case '<':
			GocQuayCay += 10;
			glutPostRedisplay();
			break;
		case ',':
			GocQuayCay -= 10;
			glutPostRedisplay();
			break;
		case '>':
			diChuyen[0] +=0.1;
			glutPostRedisplay();
			break;
		case '.':
			diChuyen[0] -= 0.1;
			glutPostRedisplay();
			break;
		case '/':
			diChuyen[2] += 0.1;
			glutPostRedisplay();
			break;
		case '?':
			diChuyen[2] -= 0.1;
			glutPostRedisplay();
			break;

		// bật/tắt đèn
		case 'i': 
			denOn = !denOn;
			if (!denOn) {
				denSave = mauAnhSang;   
				mauAnhSang = 0.0f;     
			}
			else {
				mauAnhSang = denSave;  
				if (mauAnhSang <= 0.0f) mauAnhSang = 1.0f;
			}
			glutPostRedisplay();
			break;
		case 'h': 
			fanMoveX -= fanStep;
			glutPostRedisplay();
			break;
		case 'k': 
			fanMoveX += fanStep;
			glutPostRedisplay();
			break;

		case 'u':  
			fanMoveZ += fanStep;
			glutPostRedisplay();
			break;
		case 'j':  
			fanMoveZ -= fanStep;
			glutPostRedisplay();
			break;
			// --- ĐIỀU KHIỂN GHẾ ---
		case '-': // Kéo ghế ra (Lùi ghế theo trục Z)
			posGhe[2] += 0.05f;
			glutPostRedisplay();
			break;
		case '+': // Đẩy ghế vào
			posGhe[2] -= 0.05f;
			glutPostRedisplay();
			break;

		case 'y': // Xoay ghế sang trái
			rotateGhe += 5.0f;
			glutPostRedisplay();
			break;
		case 'Y': // Xoay ghế sang phải
			rotateGhe -= 5.0f;
			glutPostRedisplay();
			break;

			// --- ĐIỀU KHIỂN BÀN (Di chuyển cả cụm bàn) ---

		case '_': // Xoay bàn sang trái
			rotateBan += 5.0f;
			glutPostRedisplay();
			break;
		case '=': // Dịch chuyển theo trục X
			posBan[0] += 0.1f;
			glutPostRedisplay();
			break;
		case 'K': // Dịch chuyển theo trục X
			posBan[0] -= 0.1f;
			glutPostRedisplay();
			break;

		case 'l': // Dịch chuyển theo trục Z (vào sâu/ra ngoài)
			posBan[2] += 0.1f;
			glutPostRedisplay();
			break;
		case 'L': // Dịch chuyển theo trục Z
			posBan[2] -= 0.1f;
			glutPostRedisplay();
			break;

			// --- ĐIỀU KHIỂN MÁY TÍNH TRÊN BÀN ---
		case ')': // Dịch máy tính sang trái
			posMayTinh[0] += 0.05f;
			glutPostRedisplay();
			break;
		case 'I': // Dịch máy tính sang phải
			posMayTinh[0] -= 0.05f;
			glutPostRedisplay();
			break;
		case 'o': // Dịch máy tính ra xa (sâu vào trong bàn)
			posMayTinh[2] -= 0.05f;
			glutPostRedisplay();
			break;
		case 'O': // Dịch máy tính lại gần
			posMayTinh[2] += 0.05f;
			glutPostRedisplay();
			break;
		case 'p': // Xoay máy tính sang trái
			rotateMayTinh += 5.0f;
			glutPostRedisplay();
			break;
		case 'P': // Xoay máy tính sang phải
			rotateMayTinh -= 5.0f;
			glutPostRedisplay();
			break;

			// Quạt treo tường
		case ';':
			gocQuayQuatTreoTuong += 20;

			if (borderCount % 2 == 0) {
				gocQuayTuocNang += 1;
			}
			else {
				gocQuayTuocNang -= 1;
			}
			if (gocQuayTuocNang == 50 || gocQuayTuocNang == -50) {
				borderCount += 1;
			}

			glutPostRedisplay();
			break;

			// Điều hoà
		case ':':
			gocDaoLaGioDH += 3;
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
		glutMouseFunc(diChuyenCua);
		glutTimerFunc(10000,tien,0);
		glutMainLoop();
	}
