#include "shader.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <stdexcept>


namespace {

	std::string ReadShaderSource(const char* filepath) {
		std::ifstream shaderFile;
		shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
		try {
			shaderFile.open(filepath);
			std::stringstream shaderStream;
			shaderStream << shaderFile.rdbuf();
			return shaderStream.str();
		}
		catch (const std::ifstream::failure&) {
			throw std::runtime_error("ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ: " + std::string(filepath));
		}
	}

	GLuint CreateShader(GLenum shaderType, const char* source) {
		GLuint shader = glCreateShader(shaderType);
		glShaderSource(shader, 1, &source, nullptr);
		glCompileShader(shader);

		GLint success;
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success) {
			GLint logLength = 0;
			glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
			std::string infoLog(static_cast<size_t>(logLength), '\0');
			glGetShaderInfoLog(shader, logLength, nullptr, infoLog.data());
			glDeleteShader(shader);
			throw std::runtime_error("ERROR::SHADER::COMPILATION_FAILED\n" + infoLog);
		}
		return shader;
	}

	GLuint CreateShaderProgram(std::vector<GLuint> shaders) {
		GLuint program = glCreateProgram();
		for (GLuint shader : shaders) {
			glAttachShader(program, shader);
		};

		glLinkProgram(program);

		GLint success;
		glGetProgramiv(program, GL_LINK_STATUS, &success);
		if (!success) {
			GLint logLength = 0;
			glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
			std::string infoLog(static_cast<size_t>(logLength), '\0');
			glGetProgramInfoLog(program, logLength, nullptr, infoLog.data());
			glDeleteProgram(program);
			throw std::runtime_error("ERROR::SHADER::PROGRAM::LINKING_FAILED\n" + infoLog);
		}

		for (GLuint shader : shaders) {
			glDeleteShader(shader);
		};
		return program;
	}

}


GraphicsShader::GraphicsShader(const char* vertexPath, const char* fragmentPath) {
	std::string vertexCode = ReadShaderSource(vertexPath);
	std::string fragmentCode = ReadShaderSource(fragmentPath);

	GLuint vertexShader = CreateShader(GL_VERTEX_SHADER, vertexCode.c_str());
	GLuint fragmentShader = CreateShader(GL_FRAGMENT_SHADER, fragmentCode.c_str());

	ID = CreateShaderProgram(std::vector<GLuint>{vertexShader, fragmentShader});
}

GraphicsShader::~GraphicsShader() {
	glDeleteProgram(ID);
}

GraphicsShader::GraphicsShader(GraphicsShader&& other) noexcept : ID(other.ID) {
	other.ID = 0;
}

GraphicsShader& GraphicsShader::operator=(GraphicsShader&& other) noexcept {
	if (this != &other) {
		glDeleteProgram(ID);
		ID = other.ID;
		other.ID = 0;
	}
	return *this;
}


void GraphicsShader::Use() {
	glUseProgram(ID);
}

void GraphicsShader::SetBool(const std::string& name, bool value) const {
	const GLint location = glGetUniformLocation(ID, name.c_str());
	glUniform1i(location, static_cast<int>(value));
}

void GraphicsShader::SetInt(const std::string& name, int value) const {
	const GLint location = glGetUniformLocation(ID, name.c_str());
	glUniform1i(location, value);
}

void GraphicsShader::SetUInt(const std::string& name, unsigned int value) const {
	const GLint location = glGetUniformLocation(ID, name.c_str());
	glUniform1ui(location, value);
}

void GraphicsShader::SetFloat(const std::string& name, float value) const {
	const GLint location = glGetUniformLocation(ID, name.c_str());
	glUniform1f(location, value);
}

void GraphicsShader::SetMat4(const std::string& name, const glm::mat4& mat) const {
	const GLint location = glGetUniformLocation(ID, name.c_str());
	glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(mat));
}

void GraphicsShader::SetMat3(const std::string& name, const glm::mat3& mat) const {
	const GLint location = glGetUniformLocation(ID, name.c_str());
	glUniformMatrix3fv(location, 1, GL_FALSE, glm::value_ptr(mat));
}

void GraphicsShader::SetVec3(const std::string& name, const glm::vec3& vec) const {
	const GLint location = glGetUniformLocation(ID, name.c_str());
	glUniform3fv(location, 1, glm::value_ptr(vec));
}

void GraphicsShader::SetVec4(const std::string& name, const glm::vec4& vec) const {
	const GLint location = glGetUniformLocation(ID, name.c_str());
	glUniform4fv(location, 1, glm::value_ptr(vec));
}

void GraphicsShader::SetUniforms(const Camera& camera, float aspectRatio) const {
	SetVec3("viewPos", camera.Position);
	SetMat4("view", camera.GetViewMatrix());
	SetMat4("projection", camera.GetProjectionMatrix(aspectRatio));
}

void GraphicsShader::SetUniforms(const DirectionalLight& dirLight) const {
	SetVec3("dirLight.direction", dirLight.Direction);
	SetVec3("dirLight.ambient", dirLight.Ambient);
	SetVec3("dirLight.diffuse", dirLight.Diffuse);
	SetVec3("dirLight.specular", dirLight.Specular);
}

void GraphicsShader::SetUniforms(const SpotLight& spotLight, const Camera& cam) const {
	SetVec3("spotLight.ambient", spotLight.Ambient);
	SetVec3("spotLight.diffuse", spotLight.Diffuse);
	SetVec3("spotLight.specular", spotLight.Specular);
	SetFloat("spotLight.cutOff", spotLight.CutOff);
	SetFloat("spotLight.outerCutOff", spotLight.OuterCutOff);
	SetVec3("spotLight.position", cam.Position);
	CameraDerived derived = cam.DeriveVectors();
	SetVec3("spotLight.direction", derived.Front);
}
void GraphicsShader::SetUniforms(const PointLight& pointLight, size_t index) const {
	std::string prefix = "pointLights[" + std::to_string(index) + "]";
	SetVec3(prefix + ".position", pointLight.Position);
	SetVec3(prefix + ".ambient", pointLight.Ambient);
	SetVec3(prefix + ".diffuse", pointLight.Diffuse);
	SetVec3(prefix + ".specular", pointLight.Specular);
	SetFloat(prefix + ".constant", pointLight.Constant);
	SetFloat(prefix + ".linear", pointLight.Linear);
	SetFloat(prefix + ".quadratic", pointLight.Quadratic);
}

ComputeShader::ComputeShader(const char* computePath) {
	std::string computeCode = ReadShaderSource(computePath);

	GLuint computeShader = CreateShader(GL_COMPUTE_SHADER, computeCode.c_str());

	ID = CreateShaderProgram(std::vector<GLuint>{computeShader});
}

ComputeShader::~ComputeShader() {
	glDeleteProgram(ID);
}

ComputeShader::ComputeShader(ComputeShader&& other) noexcept : ID(other.ID) {
	other.ID = 0;
}

ComputeShader& ComputeShader::operator=(ComputeShader&& other) noexcept {
	if (this != &other) {
		glDeleteProgram(ID);
		ID = other.ID;
		other.ID = 0;
	}
	return *this;
}


void ComputeShader::Use() {
	glUseProgram(ID);
}

void ComputeShader::SetFloat(const std::string& name, float value) const {
	const GLint location = glGetUniformLocation(ID, name.c_str());
	glUniform1f(location, value);
}