#include <crow.h>          // Crow from vcpkg
#include "MediaRepository.h"
#include "JsonSerializer.h"
#include <memory>

// ──────────────────────────────────────────────
//  CORS middleware for React dev-server
// ──────────────────────────────────────────────
struct CORSMiddleware {
    struct context {};
    void before_handle(crow::request& /*req*/, crow::response& res, context& /*ctx*/) {
        res.add_header("Access-Control-Allow-Origin",  "*");
        res.add_header("Access-Control-Allow-Methods", "GET, POST, DELETE, OPTIONS");
        res.add_header("Access-Control-Allow-Headers", "Content-Type");
    }
    void after_handle(crow::request& /*req*/, crow::response& res, context& /*ctx*/) {
        res.add_header("Access-Control-Allow-Origin", "*");
    }
};

int main() {
    try {
        crow::App<CORSMiddleware> app;

        // ─── DB Init ────────────────────────────────
        DBConfig cfg;
        // cfg.password = "yourpassword";  // override here if needed
        auto repo = std::make_shared<MediaRepository>(cfg);

        // ─── ROUTES ─────────────────────────────────

        // OPTIONS preflight
        CROW_ROUTE(app, "/api/<path>").methods("OPTIONS"_method)
        ([](const crow::request&, crow::response& res, const std::string&) {
            res.code = 204;
            res.end();
        });

        // GET /api/media — all media
        CROW_ROUTE(app, "/api/media").methods("GET"_method)
        ([&repo](const crow::request&) {
            auto list = repo->getAllMedia();
            crow::response res(200, JsonSerializer::mediaListToJson(list));
            res.set_header("Content-Type", "application/json");
            return res;
        });

        // GET /api/media/<id>
        CROW_ROUTE(app, "/api/media/<int>").methods("GET"_method)
        ([&repo](int id) {
            auto m = repo->getMediaByID(id);
            crow::response res;
            res.set_header("Content-Type", "application/json");
            if (m) {
                res.code = 200;
                res.body = JsonSerializer::mediaToJson(m);
            } else {
                res.code = 404;
                res.body = "{\"error\":\"Media not found\"}";
            }
            return res;
        });

        // GET /api/media/type/<TYPE>
        CROW_ROUTE(app, "/api/media/type/<str>").methods("GET"_method)
        ([&repo](const std::string& type) {
            auto list = repo->getMediaByType(type);
            crow::response res(200, JsonSerializer::mediaListToJson(list));
            res.set_header("Content-Type", "application/json");
            return res;
        });

        // DELETE /api/media/<id>
        CROW_ROUTE(app, "/api/media/<int>").methods("DELETE"_method)
        ([&repo](int id) {
            bool ok = repo->deleteMedia(id);
            crow::response res;
            res.set_header("Content-Type", "application/json");
            res.code = ok ? 200 : 500;
            res.body = ok ? "{\"success\":true}" : "{\"error\":\"Delete failed\"}";
            return res;
        });

        // Health check
        CROW_ROUTE(app, "/api/health")
        ([]() { return crow::response(200, "{\"status\":\"ok\"}"); });

        std::cout << "[Server] The Fluid Curator backend running on :8080\n";
        app.port(8080).run();
    } catch (const std::exception& e) {
        std::cerr << "FATAL ERROR: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
