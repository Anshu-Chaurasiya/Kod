#include <iostream>
#include <optional>
#include <string>
#include <vector>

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
                    std::optional<int> character;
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

                std::string constructClientRequest(clientRequest &request_info) {
                    std::string body =
                    "{\n"
                    "   \"jsonrpc\": \"2.0\",\n";
                    if (request_info.id.has_value()) {
                        body += "   \"id\": " + std::to_string(*request_info.id) + ",\n";
                    }
                    if (request_info.method.empty()) {
                        body += "   \"method\": \"initialize\",\n";
                    } else {
                        body += "   \"method\": \"" + request_info.method + "\",\n";
                    }
                    body += "   \"params\": {\n";
                    const auto &p = request_info.params;
                    bool has_param = false;
                    if (p.processId.has_value()) {
                        if (has_param) body += ",\n";
                        body += "       \"processId\": " + std::to_string(*p.processId);
                        has_param = true;
                    }
                    if (p.rootUri.has_value()) {
                        if (has_param) body += ",\n";
                        body += "       \"rootUri\": \"" + *p.rootUri + "\"";
                        has_param = true;
                    }
                    if (p.uri.has_value()) {
                        if (has_param) body += ",\n";
                        body += "       \"uri\": \"" + *p.uri + "\"";
                        has_param = true;
                    }
                    if (p.line.has_value()) {
                        if (has_param) body += ",\n";
                        body += "       \"line\": " + std::to_string(*p.line);
                        has_param = true;
                    }
                    if (p.character.has_value()) {
                        if (has_param) body += ",\n";
                        body += "       \"character\": " + std::to_string(*p.character);
                        has_param = true;
                    }
                    if (p.version.has_value()) {
                        if (has_param) body += ",\n";
                        body += "       \"version\": " + std::to_string(*p.version);
                        has_param = true;
                    }
                    if (p.text.has_value()) {
                        if (has_param) body += ",\n";
                        body += "       \"text\": \"" + *p.text + "\"";
                        has_param = true;
                    }
                    if (p.capabilities.has_value()) {
                        if (has_param) body += ",\n";
                        body += "       \"capabilities\": {\n";
                        const auto &c = *p.capabilities;
                        bool has_cap = false;
                        if (c.hover.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.hover ? "           \"hover\": true" : "           \"hover\": false";
                            has_cap = true;
                        }
                        if (c.completion.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.completion ? "           \"completion\": true" : "           \"completion\": false";
                            has_cap = true;
                        }
                        if (c.definition.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.definition ? "           \"definition\": true" : "           \"definition\": false";
                            has_cap = true;
                        }
                        if (c.references.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.references ? "           \"references\": true" : "           \"references\": false";
                            has_cap = true;
                        }
                        if (c.formatting.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.formatting ? "           \"formatting\": true" : "           \"formatting\": false";
                            has_cap = true;
                        }
                        if (c.publishDiagnostics.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.publishDiagnostics ? "           \"publishDiagnostics\": true" : "           \"publishDiagnostics\": false";
                            has_cap = true;
                        }
                        if (c.semanticTokens.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.semanticTokens ? "           \"semanticTokens\": true" : "           \"semanticTokens\": false";
                            has_cap = true;
                        }
                        if (c.inlayHint.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.inlayHint ? "           \"inlayHint\": true" : "           \"inlayHint\": false";
                            has_cap = true;
                        }
                        if (c.workspaceFolders.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.workspaceFolders ? "           \"workspaceFolders\": true" : "           \"workspaceFolders\": false";
                            has_cap = true;
                        }
                        if (c.symbol.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.symbol ? "           \"symbol\": true" : "           \"symbol\": false";
                            has_cap = true;
                        }
                        if (c.didChangeConfiguration.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.didChangeConfiguration ? "           \"didChangeConfiguration\": true" : "           \"didChangeConfiguration\": false";
                            has_cap = true;
                        }
                        if (c.didChangeWatchedFiles.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.didChangeWatchedFiles ? "           \"didChangeWatchedFiles\": true" : "           \"didChangeWatchedFiles\": false";
                            has_cap = true;
                        }
                        if (c.showMessage.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.showMessage ? "           \"showMessage\": true" : "           \"showMessage\": false";
                            has_cap = true;
                        }
                        if (c.logMessage.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.logMessage ? "           \"logMessage\": true" : "           \"logMessage\": false";
                            has_cap = true;
                        }
                        if (c.workDoneProgress.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.workDoneProgress ? "           \"workDoneProgress\": true" : "           \"workDoneProgress\": false";
                            has_cap = true;
                        }
                        if (c.staleRequestSupport.has_value()) {
                            if (has_cap) body += ",\n";
                            body += *c.staleRequestSupport ? "           \"staleRequestSupport\": true" : "           \"staleRequestSupport\": false";
                            has_cap = true;
                        }
                        if (has_cap) {
                            body += "\n";
                            body += "       }";
                            has_param = true;
                        }
                        if (has_param) { 
                            body += "\n";
                            body += "   }\n";
                            body += "}\n";
                        }
                    }
                    return "Content-Length: " + std::to_string(body.size()) + "\r\n\r\n" + body;
                }
        };

        class server {
            public:
                struct position {
                    int line = 0;
                    int character = 0;
                };

                struct range {
                    position start;
                    position end;
                };

                struct location {
                    std::string uri;
                    range textRange;
                };

                struct textEdit {
                    range textRange;
                    std::string newText;
                };

                struct markupContent {
                    std::string kind;
                    std::string value;
                };

                struct completionOptions {
                    std::optional<std::vector<std::string>> triggerCharacters;
                    std::optional<bool> resolveProvider;
                };

                struct semanticTokensLegend {
                    std::vector<std::string> tokenTypes;
                    std::vector<std::string> tokenModifiers;
                };

                struct semanticTokensOptions {
                    semanticTokensLegend legend;
                    std::optional<bool> full;
                    std::optional<bool> rangeSupport;
                };

                struct serverCapabilities {
                    std::optional<int> textDocumentSync;
                    std::optional<bool> hoverProvider;
                    std::optional<bool> definitionProvider;
                    std::optional<bool> referencesProvider;
                    std::optional<bool> documentFormattingProvider;
                    std::optional<completionOptions> completionProvider;
                    std::optional<semanticTokensOptions> semanticTokensProvider;
                };

                struct serverInfo {
                    std::string name;
                    std::optional<std::string> version;
                };

                struct initializeResult {
                    serverCapabilities capabilities;
                    std::optional<serverInfo> serverInfoData;
                };

                struct hoverResult {
                    markupContent contents;
                    std::optional<range> textRange;
                };

                struct completionItem {
                    std::string label;
                    std::optional<int> kind;
                    std::optional<std::string> detail;
                    std::optional<std::string> insertText;
                };

                struct completionList {
                    bool isIncomplete = false;
                    std::vector<completionItem> items;
                };

                struct semanticTokensResult {
                    std::optional<std::string> resultId;
                    std::vector<int> data;
                };

                struct responseError {
                    int code = 0;
                    std::string message;
                    std::optional<std::string> data;
                };

                struct serverResult {
                    std::optional<initializeResult> initialize;
                    std::optional<hoverResult> hover;
                    std::optional<std::vector<location>> definitions;
                    std::optional<completionList> completion;
                    std::optional<std::vector<textEdit>> edits;
                    std::optional<semanticTokensResult> semanticTokens;
                    std::optional<bool> isNull;
                };

                struct serverResponse {
                    std::string jsonrpc = "2.0";
                    std::optional<int> id;
                    std::optional<std::string> idStr;
                    std::optional<serverResult> result;
                    std::optional<responseError> error;
                };

                serverResponse parseServerResponse(std::string serverJson) {
                    
                }
        };
};