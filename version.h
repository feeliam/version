#pragma once

#include <string>

#include "version_config.h"

#define PRODUCT_VERSION_MAJOR 0
#define PRODUCT_VERSION_MINOR 1
#define PRODUCT_VERSION_PATCH 0

#define PRODUCT_STRINGIFY_IMPL(value) #value
#define PRODUCT_STRINGIFY(value) PRODUCT_STRINGIFY_IMPL(value)

#define PRODUCT_VERSION_STRING                         \
  "v" PRODUCT_STRINGIFY(PRODUCT_VERSION_MAJOR) "."    \
      PRODUCT_STRINGIFY(PRODUCT_VERSION_MINOR) "."     \
      PRODUCT_STRINGIFY(PRODUCT_VERSION_PATCH)



class Version {
 public:
  static const Version& Instance();

  static std::string PrintText();
  static std::string PrintPanel();

  const std::string& version() const;
  const std::string& major_version() const;
  const std::string& minor_version() const;
  const std::string& patch_version() const;
  const std::string& base_version() const;
  const std::string& commit_time() const;
  const std::string& commit_id() const;

 private:
  Version();
  Version(const Version&) = delete;
  Version& operator=(const Version&) = delete;

  std::string BuildText() const;
  std::string BuildPanel() const;

  std::string version_;
  std::string major_version_;
  std::string minor_version_;
  std::string patch_version_;
  std::string base_version_;
  std::string commit_time_;
  std::string commit_id_;
  std::string md5_;
};


