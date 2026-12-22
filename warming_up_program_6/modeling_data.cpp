#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <windows.h>

// 1. 3차원 정점 (Vertex) 구조체
struct Vertex {
    float x, y, z;

    // 정점 중복 체크를 위한 비교 연산자 오버로딩
    bool operator==(const Vertex& other) const {
        return (std::fabs(x - other.x) < 1e-5f) &&
               (std::fabs(y - other.y) < 1e-5f) &&
               (std::fabs(z - other.z) < 1e-5f);
    }
};

// 2. 2차원 텍스처 좌표 (Texture Coordinate) 구조체
struct TextureCoord {
    float s, t;
};

// 3. Face의 각 꼭짓점 정보 (정점 인덱스와 텍스처 인덱스 쌍)
struct FaceVertex {
    int vertexIndex;   // 1-based index
    int textureIndex;  // 1-based index, 텍스처가 없는 경우 -1
};

// 4. 삼각형 면 (Face) 구조체
struct Face {
    int faceId;                        // Face 번호 (1-based)
    std::vector<FaceVertex> vertices;  // 꼭짓점 정보 (삼각형이므로 반드시 크기 3이어야 함)
};

// 5. 파싱 완료된 3D 모델 데이터 저장소
class Model {
private:
    std::vector<Vertex> vertices;
    std::vector<TextureCoord> textureCoords;
    std::vector<Face> faces;
    std::string modelName;

public:
    Model(const std::string& name) : modelName(name) {}

    void addVertex(const Vertex& v) { vertices.push_back(v); }
    void addTextureCoord(const TextureCoord& vt) { textureCoords.push_back(vt); }
    void addFace(const Face& f) { faces.push_back(f); }

    const std::vector<Vertex>& getVertices() const { return vertices; }
    const std::vector<TextureCoord>& getTextureCoords() const { return textureCoords; }
    const std::vector<Face>& getFaces() const { return faces; }
    std::string getName() const { return modelName; }

    // 전체 정점 중 좌표 중복 존재 여부 체크
    bool checkDuplicateVertices(std::pair<int, int>& duplicatePair) const {
        for (size_t i = 0; i < vertices.size(); ++i) {
            for (size_t j = i + 1; j < vertices.size(); ++j) {
                if (vertices[i] == vertices[j]) {
                    duplicatePair = { static_cast<int>(i + 1), static_cast<int>(j + 1) };
                    return true;    // 중복 존재
                }
            }
        }
        return false;   // 중복 없음
    }

    void clear() {
        vertices.clear();
        textureCoords.clear();
        faces.clear();
    }
};

// 6. 파일 파싱 및 철저한 예외 검증 클래스
class ModelParser {
public:
    static bool parseFile(const std::string& filePath, Model& outModel) {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            std::cerr << "[에러] 파일을 열 수 없습니다: " << filePath << std::endl;
            return false;
        }

        outModel.clear();
        std::string line;
        int lineNum = 0;
        int faceCount = 0;

        while (std::getline(file, line)) {
            lineNum++;
            line = trim(line);
            
            // 빈 줄 및 주석(#) 처리
            if (line.empty() || line[0] == '#') {
                continue;
            }

            // 1. vt (텍스처 좌표) 줄 파싱 (vt0.0 0.0 과 같은 비공백 포맷 포함 처리)
            if (line.rfind("vt", 0) == 0) {
                std::string content = line.substr(2); // "vt" 제거
                content = trim(content);
                std::stringstream ss(content);
                float s, t;
                if (!(ss >> s >> t)) {
                    std::cerr << "[에러] Line " << lineNum << ": 올바르지 않은 텍스처 좌표 형식입니다. (수치 파싱 실패)" << std::endl;
                    return false;
                }
                
                // 텍스처 좌표 범위 체크 (0.0 <= s, t <= 1.0)
                if (s < 0.0f || s > 1.0f || t < 0.0f || t > 1.0f) {
                    std::cerr << "[에러] Line " << lineNum << ": 텍스처 좌표 범위를 벗어났습니다. [0.0, 1.0] -> vt " << s << " " << t << std::endl;
                    return false;
                }

                // 남은 불필요 문자 여부 체크
                std::string extra;
                if (ss >> extra) {
                    std::cerr << "[에러] Line " << lineNum << ": vt 데이터에 허용되지 않는 추가 값이 존재합니다: " << extra << std::endl;
                    return false;
                }

                outModel.addTextureCoord({ s, t });
            }
            // 2. v (정점 좌표) 줄 파싱
            else if (line.rfind("v", 0) == 0) {
                std::string content = line.substr(1); // "v" 제거
                content = trim(content);
                std::stringstream ss(content);
                float x, y, z;
                if (!(ss >> x >> y >> z)) {
                    std::cerr << "[에러] Line " << lineNum << ": 올바르지 않은 정점 좌표 형식입니다. (수치 파싱 실패)" << std::endl;
                    return false;
                }

                // 정점 좌표 범위 체크 (-1.0 <= x, y, z <= 1.0)
                if (x < -1.0f || x > 1.0f || y < -1.0f || y > 1.0f || z < -1.0f || z > 1.0f) {
                    std::cerr << "[에러] Line " << lineNum << ": 정점 좌표 범위를 벗어났습니다. [-1.0, 1.0] -> v " << x << " " << y << " " << z << std::endl;
                    return false;
                }

                // 남은 불필요 문자 여부 체크
                std::string extra;
                if (ss >> extra) {
                    std::cerr << "[에러] Line " << lineNum << ": v 데이터에 허용되지 않는 추가 값이 존재합니다: " << extra << std::endl;
                    return false;
                }

                outModel.addVertex({ x, y, z });
            }
            // 3. f (페이스) 줄 파싱
            else if (line.rfind("f", 0) == 0) {
                // 한 줄에 여러 f가 있을 수 있으므로 공백 기준으로 토큰화
                std::vector<std::string> tokens;
                std::stringstream ss(line);
                std::string token;
                while (ss >> token) {
                    tokens.push_back(token);
                }

                // 토큰들을 f 단위로 그룹화
                std::vector<std::vector<std::string>> faceGroupTokens;
                std::vector<std::string> currentFaceTokens;

                for (const auto& tok : tokens) {
                    if (tok == "f") {
                        if (!currentFaceTokens.empty()) {
                            faceGroupTokens.push_back(currentFaceTokens);
                            currentFaceTokens.clear();
                        }
                    } else {
                        currentFaceTokens.push_back(tok);
                    }
                }
                if (!currentFaceTokens.empty()) {
                    faceGroupTokens.push_back(currentFaceTokens);
                }

                // 각 Face 그룹별로 파싱 및 예외 처리 검사
                for (const auto& fTokens : faceGroupTokens) {
                    faceCount++;
                    if (!processFace(fTokens, faceCount, lineNum, outModel)) {
                        return false;
                    }
                }
            }
            // 4. 허용되지 않는 식별자/문자 에러
            else {
                std::cerr << "[에러] Line " << lineNum << ": 허용되지 않는 잘못된 문자 또는 식별자 '" << line[0] << "' 가 포함되어 있습니다. (전체 행: \"" << line << "\")" << std::endl;
                return false;
            }
        }

        file.close();
        return true;
    }

private:
    static bool processFace(const std::vector<std::string>& tokens, int faceId, int lineNum, Model& model) {
        // 예외 처리 1) 삼각형이 이루어지지 않는 경우 (꼭짓점이 3개가 아닌 경우)
        if (tokens.size() != 3) {
            std::cerr << "[에러] Line " << lineNum << ": Face " << faceId 
                      << "의 꼭짓점 개수가 " << tokens.size() << "개입니다. (삼각형은 반드시 3개의 꼭짓점을 가져야 합니다.)" << std::endl;
            return false;
        }

        Face face;
        face.faceId = faceId;

        for (const auto& token : tokens) {
            FaceVertex fv;
            size_t slashPos = token.find('/');
            
            if (slashPos == std::string::npos) {
                // 텍스처 인덱스가 없는 형식 (예: f 1 2 3)
                // 문자값 포함 여부를 체크하기 위해 완전한 파싱 성공 여부 확인
                try {
                    size_t processedChars = 0;
                    fv.vertexIndex = std::stoi(token, &processedChars);
                    if (processedChars != token.size()) {
                        throw std::invalid_argument("잘못된 인덱스 문자 포함");
                    }
                    fv.textureIndex = -1;
                } catch (...) {
                    std::cerr << "[에러] Line " << lineNum << ": Face " << faceId 
                              << "에 정수가 아닌 잘못된 문자값 '" << token << "' 이 포함되어 있습니다." << std::endl;
                    return false;
                }
            } else {
                // 텍스처 인덱스가 있는 형식 (예: f 1/1)
                std::string vPart = token.substr(0, slashPos);
                std::string tPart = token.substr(slashPos + 1);

                try {
                    size_t p1 = 0, p2 = 0;
                    fv.vertexIndex = std::stoi(vPart, &p1);
                    fv.textureIndex = std::stoi(tPart, &p2);
                    if (p1 != vPart.size() || p2 != tPart.size()) {
                        throw std::invalid_argument("잘못된 인덱스 문자 포함");
                    }
                } catch (...) {
                    std::cerr << "[에러] Line " << lineNum << ": Face " << faceId 
                              << "에 정수가 아닌 잘못된 문자값 '" << token << "' 이 포함되어 있습니다." << std::endl;
                    return false;
                }
            }

            // 예외 처리 3) 인덱스 범위 외의 인덱스로 삼각형, 텍스처를 구성하려 하는 경우
            if (fv.vertexIndex < 1 || fv.vertexIndex > static_cast<int>(model.getVertices().size())) {
                std::cerr << "[에러] Line " << lineNum << ": Face " << faceId 
                          << "의 정점 인덱스(" << fv.vertexIndex << ")가 범위를 벗어났습니다. "
                          << "(유효 범위: 1 ~ " << model.getVertices().size() << ")" << std::endl;
                return false;
            }
            if (fv.textureIndex != -1) {
                if (fv.textureIndex < 1 || fv.textureIndex > static_cast<int>(model.getTextureCoords().size())) {
                    std::cerr << "[에러] Line " << lineNum << ": Face " << faceId 
                              << "의 텍스처 인덱스(" << fv.textureIndex << ")가 범위를 벗어났습니다. "
                              << "(유효 범위: 1 ~ " << model.getTextureCoords().size() << ")" << std::endl;
                    return false;
                }
            }

            face.vertices.push_back(fv);
        }

        // 예외 처리 2) 삼각형 꼭짓점의 정점 인덱스 또는 실제 좌표 값이 중복된 경우
        int idx1 = face.vertices[0].vertexIndex;
        int idx2 = face.vertices[1].vertexIndex;
        int idx3 = face.vertices[2].vertexIndex;

        // 인덱스 자체 중복 체크
        if (idx1 == idx2 || idx2 == idx3 || idx3 == idx1) {
            std::cerr << "[에러] Line " << lineNum << ": Face " << faceId 
                      << "의 꼭짓점 인덱스가 서로 중복되어 삼각형을 생성할 수 없습니다. (인덱스: " 
                      << idx1 << ", " << idx2 << ", " << idx3 << ")" << std::endl;
            return false;
        }

        // 실제 가리키는 3차원 정점 좌표의 중복 체크
        const Vertex& v1 = model.getVertices()[idx1 - 1];
        const Vertex& v2 = model.getVertices()[idx2 - 1];
        const Vertex& v3 = model.getVertices()[idx3 - 1];
        if (v1 == v2 || v2 == v3 || v3 == v1) {
            std::cerr << "[에러] Line " << lineNum << ": Face " << faceId 
                      << "의 꼭짓점들이 실제 좌표상으로 완전히 같아(중복) 선분 또는 점으로 축소되므로 삼각형을 형성할 수 없습니다." << std::endl;
            return false;
        }

        model.addFace(face);
        return true;
    }

    static std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, (last - first + 1));
    }
};

// 7. 삼각형 면(f)의 개수만큼 삼각형의 좌표값과 텍스처 좌표값을 출력하고 적는 클래스
class ModelWriter {
public:
    static std::string formatFloat(float value) {
        std::string str = std::to_string(value);
        if (str.find('.') != std::string::npos) {
            while (str.size() > 2 && str.back() == '0' && str[str.size() - 2] != '.') {
                str.pop_back();
            }
        }
        return str;
    }

    static void printModelInfo(const Model& model, std::ostream& out) {
        const auto& vertices = model.getVertices();
        const auto& textures = model.getTextureCoords();
        const auto& faces = model.getFaces();

        for (const auto& face : faces) {
            int idx1 = face.vertices[0].vertexIndex;
            int idx2 = face.vertices[1].vertexIndex;
            int idx3 = face.vertices[2].vertexIndex;

            out << "• Face " << face.faceId << " (" << idx1 << ", " << idx2 << ", " << idx3 << "):\n";
            
            // Vertex 좌표 정보 출력
            const auto& v1 = vertices[idx1 - 1];
            const auto& v2 = vertices[idx2 - 1];
            const auto& v3 = vertices[idx3 - 1];
            
            out << "         vertex (" << formatFloat(v1.x) << ", " << formatFloat(v1.y) << ", " << formatFloat(v1.z) << ") "
                << "(" << formatFloat(v2.x) << ", " << formatFloat(v2.y) << ", " << formatFloat(v2.z) << ") "
                << "(" << formatFloat(v3.x) << ", " << formatFloat(v3.y) << ", " << formatFloat(v3.z) << ")\n";

            int t1 = face.vertices[0].textureIndex;
            int t2 = face.vertices[1].textureIndex;
            int t3 = face.vertices[2].textureIndex;

            if (t1 != -1 && t2 != -1 && t3 != -1) {
                const auto& vt1 = textures[t1 - 1];
                const auto& vt2 = textures[t2 - 1];
                const auto& vt3 = textures[t3 - 1];
                out << "         texture (" << formatFloat(vt1.s) << ", " << formatFloat(vt1.t) << ") "
                    << "(" << formatFloat(vt2.s) << ", " << formatFloat(vt2.t) << ") "
                    << "(" << formatFloat(vt3.s) << ", " << formatFloat(vt3.t) << ")\n";
            }
        }

        // 정점의 좌표값 중복 체크
        std::pair<int, int> duplicatePair;
        if (model.checkDuplicateVertices(duplicatePair)) {
            out << "• Duplicate vertex value found at Index " << duplicatePair.first << " and " << duplicatePair.second << "\n";
        } else {
            out << "• No duplicate vertex value\n";
        }
    }

    static bool saveToFile(const std::string& outputPath, const Model& model) {
        std::ofstream outFile(outputPath);
        if (!outFile.is_open()) {
            std::cerr << "[에러] 출력 파일을 저장할 수 없습니다: " << outputPath << std::endl;
            return false;
        }
        printModelInfo(model, outFile);
        outFile.close();
        return true;
    }
};

int main() {
    // 윈도우 콘솔 한글 인코딩 설정 (UTF-8)
    SetConsoleOutputCP(CP_UTF8);

    std::vector<std::string> dataFiles = {
        "cube_data_set.txt",
        "square_pyramid_data_set.txt",
        "tetrahedron_data_set.txt"
    };

    std::cout << "==========================================================" << std::endl;
    std::cout << "          문자열 데이터 파싱 및 저장 검증 프로그램        " << std::endl;
    std::cout << "==========================================================\n" << std::endl;

    for (const auto& file : dataFiles) {
        std::cout << "----------------------------------------------------------" << std::endl;
        std::cout << "[파일 파싱] " << file << " 읽기 시작..." << std::endl;
        
        Model model(file);
        if (ModelParser::parseFile(file, model)) {
            std::cout << "[성공] " << file << " 파싱 및 예외 처리 검증 완료." << std::endl;
            std::cout << "\n[파싱 결과 상세]" << std::endl;
            
            // 화면 콘솔에 출력
            ModelWriter::printModelInfo(model, std::cout);

            // 결과를 _output.txt 파일로 저장
            std::string outName = file.substr(0, file.find_last_of('.')) + "_output.txt";
            if (ModelWriter::saveToFile(outName, model)) {
                std::cout << "\n[저장 완료] 성공적으로 파일 저장됨: " << outName << std::endl;
            }
        } else {
            std::cout << "❌ [실패] " << file << " 파일 파싱 중 예외/에러가 감지되어 실패했습니다." << std::endl;
        }
        std::cout << "----------------------------------------------------------\n" << std::endl;
    }

    return 0;
}
