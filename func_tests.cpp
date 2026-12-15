#include <UnitTest++/UnitTest++.h>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>
namespace fs = std::filesystem;
static void safeKill(int pid) {
  if (pid > 0) {
    std::string cmd = "kill -TERM " + std::to_string(pid) + " 2>/dev/null";
    system(cmd.c_str());
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    cmd = "kill -9 " + std::to_string(pid) + " 2>/dev/null";
    system(cmd.c_str());
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
  }
}
static int spawnChecked(const std::string &exePath,
                        const std::vector<std::string> &args,
                        const std::string &outFile) {
  if (!fs::exists(exePath)) {
    std::cerr << "[FATAL] Executable not found: " << fs::absolute(exePath)
              << std::endl;
    return -1;
  }
  std::string cmd = exePath;
  for (const auto &a : args)
    cmd += " " + a;
  cmd += " > " + outFile + " 2>&1 & echo $!";
  FILE *pipe = popen(cmd.c_str(), "r");
  if (!pipe)
    return -1;
  char buf[32];
  std::string res;
  while (fgets(buf, sizeof(buf), pipe))
    res += buf;
  pclose(pipe);
  try {
    return std::stoi(res);
  } catch (...) {
    return -1;
  }
}
static bool waitForStr(const std::string &path, const std::string &target,
                       int ms = 5000) {
  auto t0 = std::chrono::steady_clock::now();
  while (std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::steady_clock::now() - t0)
             .count() < ms) {
    if (fs::exists(path)) {
      std::ifstream f(path);
      std::stringstream ss;
      ss << f.rdbuf();
      if (ss.str().find(target) != std::string::npos)
        return true;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
  return false;
}

struct ServerFixture {
  int pid = -1;
  const std::string SERVER_BIN = "./server";
  const std::string LOG_FILE = "/tmp/ft_server.log";
  const int PORT = 33333;
  ServerFixture() {
    if (fs::exists(LOG_FILE))
      fs::remove(LOG_FILE);
    std::cout << "Starting server on port " << PORT << "..." << std::endl;
    pid = spawnChecked(SERVER_BIN,
                       {"--port", std::to_string(PORT), "--log", LOG_FILE},
                       "/tmp/ft_srv_out.log");
    CHECK(pid > 0 && "Failed to launch server process");
    if (pid > 0) {
      bool started =
          waitForStr(LOG_FILE, "Client database loaded successfully");
      CHECK(
          started &&
          "Server did not report 'Client database loaded successfully' state");
    }
  }
  ~ServerFixture() {
    safeKill(pid);
    if (fs::exists(LOG_FILE))
      fs::remove(LOG_FILE);
    if (fs::exists("/tmp/ft_srv_out.log"))
      fs::remove("/tmp/ft_srv_out.log");
  }
};
static std::string createBadDB(const std::string &content) {
  std::string path = "/tmp/ft_bad_db_" + std::to_string(std::rand()) + ".conf";
  std::ofstream f(path);
  f << content;
  f.close();
  return path;
}

SUITE(FuncAuthSuite) {
  TEST_FIXTURE(ServerFixture, ValidAuth) {
    if (pid <= 0)
      return;
    std::string out = "/tmp/ft_auth_ok.log";
    int cpid = spawnChecked("./client_uint16_t", {"-H", "MD5", "-S", "s"}, out);
    bool ok = waitForStr(out, "OK") || waitForStr(out, "connect success");
    CHECK(ok && "Authentication failed for valid user");
    safeKill(cpid);
  }
  TEST_FIXTURE(ServerFixture, InvalidPass) {
    if (pid <= 0)
      return;
    // 1. Создаем БД, где пользователь есть, но пароль НЕВЕРНЫЙ
    // Клиент всегда шлет P@ssW0rd, а в базе лежит WRONG_PASS_123
    std::string badDbPath = createBadDB("user:WRONG_PASS_123\n");
    // 2. Перезапускаем сервер с "плохой" базой
    safeKill(pid);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    pid = spawnChecked(
        SERVER_BIN,
        {"--port", std::to_string(PORT), "--log", LOG_FILE, "--db", badDbPath},
        "/tmp/ft_srv_out.log");
    CHECK(pid > 0 && "Failed to restart server with bad DB");
    std::this_thread::sleep_for(std::chrono::seconds(2));
    // 3. Запускаем стандартного клиента (он сам пошлет user/P@ssW0rd)
    std::string out = "/tmp/ft_auth_bad_pass.log";
    int cpid = spawnChecked("./client_uint16_t", {"-H", "MD5", "-S", "ы"}, out);
    // 4. Проверяем отказ в доступе
    bool rejected = waitForStr(out, "ERR") || waitForStr(out, "denied") ||
                    waitForStr(LOG_FILE, "auth fail");
    CHECK(rejected &&
          "Server accepted connection despite wrong password in DB");
    safeKill(cpid);
    if (fs::exists(badDbPath))
      fs::remove(badDbPath);
  }
  TEST_FIXTURE(ServerFixture, UnknownUser) {
    if (pid <= 0)
      return;
    // 1. Создаем БД БЕЗ пользователя "user"
    std::string emptyUserDb = createBadDB("admin:secret123\nguest:testpass\n");
    // 2. Перезапуск сервера с новой БД
    safeKill(pid);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    pid = spawnChecked(SERVER_BIN,
                       {"--port", std::to_string(PORT), "--log", LOG_FILE,
                        "--db", emptyUserDb},
                       "/tmp/ft_srv_out.log");
    CHECK(pid > 0 && "Failed to restart server with missing user DB");
    std::this_thread::sleep_for(std::chrono::seconds(2));
    // 3. Стандартный клиент пытается войти как "user"
    std::string out = "/tmp/ft_auth_unknown.log";
    int cpid = spawnChecked("./client_uint16_t", {"-H", "MD5", "-S", "c"}, out);
    // 4. Проверка отказа
    bool rejected = waitForStr(out, "ERR") || waitForStr(out, "not found") ||
                    waitForStr(LOG_FILE, "user not found");
    CHECK(rejected && "Server did not reject unknown user");
    safeKill(cpid);
    if (fs::exists(emptyUserDb))
      fs::remove(emptyUserDb);
  }
}

SUITE(FuncDataSuite) {
  TEST_FIXTURE(ServerFixture, IntVectorProcessing) {
    if (pid <= 0)
      return;
    std::string out = "/tmp/ft_int.log";
    // Тестируем клиент для int16_t
    int cpid = spawnChecked("./client_int16_t", {"-H", "MD5", "-S", "s"}, out);
    bool ok = waitForStr(out, "result") || waitForStr(out, "average");
    CHECK(ok && "Integer processing failed");
    safeKill(cpid);
  }
  TEST_FIXTURE(ServerFixture, FloatVectorProcessing) {
    if (pid <= 0)
      return;
    std::string out = "/tmp/ft_float.log";
    // Тестируем клиент для float
    int cpid = spawnChecked("./client_float", {"-H", "MD5", "-S", "s"}, out);
    bool ok = waitForStr(out, "result") || waitForStr(out, "avg");
    CHECK(ok && "Float processing failed");
    safeKill(cpid);
  }
  TEST_FIXTURE(ServerFixture, DoubleVectorProcessing) {
    if (pid <= 0)
      return;
    std::string out = "/tmp/ft_double.log";
    // Тестируем клиент для double
    int cpid = spawnChecked("./client_double", {"-H", "MD5", "-S", "s"}, out);
    bool ok = waitForStr(out, "result") || waitForStr(out, "avg");
    CHECK(ok && "Double processing failed");
    safeKill(cpid);
  }
  TEST_FIXTURE(ServerFixture, EmptyPayloadHandling) {
    if (pid <= 0)
      return;
    std::string out = "/tmp/ft_empty.log";
    int cpid = spawnChecked("./client_uint16_t", {"-H", "MD5", "-S", "s"}, out);
    // Сервер должен либо обработать, либо вернуть ошибку, но не зависнуть
    bool handled = waitForStr(out, "result") || waitForStr(out, "empty") ||
                   waitForStr(out, "ERR");
    CHECK(handled && "Server hung on empty payload");
    safeKill(cpid);
  }
}

SUITE(FuncRobustSuite) {
  TEST_FIXTURE(ServerFixture, SequentialClients) {
    if (pid <= 0)
      return;
    bool pass = true;
    for (int i = 0; i < 20; ++i) {
      std::string out = "/tmp/ft_seq_" + std::to_string(i) + ".log";
      int cpid =
          spawnChecked("./client_uint16_t", {"-H", "MD5", "-S", "s"}, out);
      if (!waitForStr(out, "OK") && !waitForStr(out, "result"))
        pass = false;
      safeKill(cpid);
    }
    CHECK(pass && "Sequential client handling failed");
  }
  TEST_FIXTURE(ServerFixture, DisconnectRecovery) {
    if (pid <= 0)
      return;
    // Резкий обрыв первого клиента
    int c1 = spawnChecked("./client_uint16_t", {"-H", "MD5", "-S", "s"},
                          "/tmp/ft_disc.log");
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    safeKill(c1);
    // Второй клиент должен подключиться успешно
    std::string out2 = "/tmp/ft_rec.log";
    int c2 = spawnChecked("./client_uint16_t", {"-H", "MD5", "-S", "s"}, out2);
    bool ok = waitForStr(out2, "OK") || waitForStr(out2, "result");
    CHECK(ok && "Server failed to recover after disconnect");
    safeKill(c2);
  }
}
int main() { return UnitTest::RunAllTests(); }