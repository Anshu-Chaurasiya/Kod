#include <iostream>
#include <optional>
#include <string>

class LSP {
    public:
        class client {
            public: 
                struct clientCapablities {
                    std::optional<bool> hover;
                    std::optional<bool> completion;
                    std::optional<bool> definition;
                    std::optional<bool> references;
                    std::optional<bool> formatting;
                    std::optional<bool> publishDiagnostics;
                    std::optional<bool> semanticTokens;
                    std::optional<bool> inlayHint;
                    std::optional<bool> workspaceFolders;
                    std::optional<bool> symbol;
                    std::optional<bool> didChangeConfiguration;
                    std::optional<bool> didChangeWatchedFiles;
                    std::optional<bool> showMessage;
                    std::optional<bool> logMessage;
                    std::optional<bool> workDoneProgress;
                    std::optional<bool> staleRequestSupport;
                };

                struct clientParams {
                    std::optional<std::string> uri;
                    std::optional<int> line;
                    std::optional<int> character = 0;
                    std::optional<int> version;
                    std::optional<std::string> text;
                    std::optional<std::string> rootUri;
                    std::optional<int> processId;
                    std::optional<clientCapablities> capabilities;
                };

                struct clientRequest {
                    std::optional<unsigned int> id = 0;
                    std::string method = "";
                    clientParams params;
                };

                enum class typesofRequest {
                    Initialize,
                    Initialized,
                    didOpen,
                    hover,
                    shutdown,
                    Exit
                };
                std::string constructClientRequest(clientRequest &request_info, typesofRequest type) {
                    std::string body;
                    const auto &p = request_info.params;

                    switch (type) {
                        case typesofRequest::Initialize: {
                            std::string method = request_info.method.empty() ? "initialize" : request_info.method;
                            std::string pid = p.processId.has_value() ? std::to_string(*p.processId) : "null";
                            std::string root = p.rootUri.has_value() ? ("\"" + *p.rootUri + "\"") : "null";
                            body =
                                "{\n"
                                "   \"jsonrpc\": \"2.0\",\n"
                                "   \"id\": " + std::to_string(request_info.id.value_or(0)) + ",\n"
                                "   \"method\": \"" + method + "\",\n"
                                "   \"params\": {\n"
                                "       \"processId\": " + pid + ",\n"
                                "       \"rootUri\": " + root + ",\n"
                                "       \"capabilities\": {}\n"
                                "   }\n"
                                "}\n";
                            break;
                        }
                        case typesofRequest::Initialized: {
                            std::string method = request_info.method.empty() ? "initialized" : request_info.method;
                            body =
                                "{\n"
                                "   \"jsonrpc\": \"2.0\",\n"
                                "   \"method\": \"" + method + "\",\n"
                                "   \"params\": {}\n"
                                "}\n";
                            break;
                        }
                        case typesofRequest::didOpen: {
                            std::string method = request_info.method.empty() ? "textDocument/didOpen" : request_info.method;
                            std::string uri = p.uri.value_or("");
                            int version = p.version.value_or(1);
                            std::string text = p.text.value_or("");
                            body =
                                "{\n"
                                "   \"jsonrpc\": \"2.0\",\n"
                                "   \"method\": \"" + method + "\",\n"
                                "   \"params\": {\n"
                                "       \"textDocument\": {\n"
                                "           \"uri\": \"" + uri + "\",\n"
                                "           \"languageId\": \"cpp\",\n"
                                "           \"version\": " + std::to_string(version) + ",\n"
                                "           \"text\": \"" + text + "\"\n"
                                "       }\n"
                                "   }\n"
                                "}\n";
                            break;
                        }
                        case typesofRequest::hover: {
                            std::string method = request_info.method.empty() ? "textDocument/hover" : request_info.method;
                            std::string uri = p.uri.value_or("");
                            int line = p.line.value_or(0);
                            int character = p.character.value_or(0);
                            body =
                                "{\n"
                                "   \"jsonrpc\": \"2.0\",\n"
                                "   \"id\": " + std::to_string(request_info.id.value_or(0)) + ",\n"
                                "   \"method\": \"" + method + "\",\n"
                                "   \"params\": {\n"
                                "       \"textDocument\": {\n"
                                "           \"uri\": \"" + uri + "\"";
                            if (p.version.has_value()) {
                                body += ",\n           \"version\": " + std::to_string(*p.version);
                            }
                            if (p.text.has_value()) {
                                body += ",\n           \"text\": \"" + *p.text + "\"";
                            }
                            body +=
                                "\n       },\n"
                                "       \"position\": {\n"
                                "           \"line\": " + std::to_string(line) + ",\n"
                                "           \"character\": " + std::to_string(character) + "\n"
                                "       }\n"
                                "   }\n"
                                "}\n";
                            break;
                        }
                        case typesofRequest::shutdown: {
                            std::string method = request_info.method.empty() ? "shutdown" : request_info.method;
                            body =
                                "{\n"
                                "   \"jsonrpc\": \"2.0\",\n"
                                "   \"id\": " + std::to_string(request_info.id.value_or(0)) + ",\n"
                                "   \"method\": \"" + method + "\",\n"
                                "   \"params\": null\n"
                                "}\n";
                            break;
                        }
                        case typesofRequest::Exit: {
                            std::string method = request_info.method.empty() ? "exit" : request_info.method;
                            body =
                                "{\n"
                                "   \"jsonrpc\": \"2.0\",\n"
                                "   \"method\": \"" + method + "\"\n"
                                "}\n";
                            break;
                        }
                    }

                    return "Content-Length: " + std::to_string(body.size()) + "\r\n\r\n" + body;
                }
        };

        class server {
            public:
                
        };
};