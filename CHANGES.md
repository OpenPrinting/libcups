Changes in libcups
==================

v3.0.6 - YYYY-MM-DD
-------------------

- Updated `httpSeparateURI` to require at least 2 bytes for the resource buffer
  (Issue #261)
- Updated the documentation for `cupsRasterRead/WritePixels` to be explicit that
  only whole lines of raster pixels can be read/written at a time.
- Updated `ippValidateAttribute` to allow mixed case for naturalLanguage values.
- Fixed `httpAsssembleURI/f` support for already-bracketed IPv6 addresses
  (Issue #235)
- Fixed TLS negotiation when connected using a numeric address (Issue #236)
- Fixed parsing of the userinfo section of URIs (Issue #238)
- Fixed handling of "require_ca" argument to `httpConnectURI` with non-TLS
  schemes (Issue #239)
- Fixed handling of "ATTR-IF-[NOT-]DEFINED" in IPP files (Issue #240)
- Fixed some memory leaks in the OpenSSL code (Issue #241)
- Fixed handling of the "require_ca" argument to `cupsGetCredentialsTrust`
  (Issue #243)
- Fixed OpenSSL validation of commonName values containing nul bytes
  (Issue #244)
- Fixed `ippDeleteValues` when deleting the last value (Issue #251)
- Fixed `ipptool` XML output with incorrect UTF-8 data from printer (Issue #257)
- Fixed `ippFindNextAttribute` with collections (Issue #258)
- Fixed `ipptool` reporting of "COUNT" and "SAME-COUNT-AS" violations
  (Issue #259)
- Fixed deadlock issue in `ippValidateAttribute` (Issue #263)
- Fixed missing `ippRead` error out with an extra endCollection tag (Issue #265)
- Fixed `httpSeparateURI` with percent-encoded control characters (Issue #266)
- Fixed `ipptool` string length checks for "OF-TYPE" expressions (Issue #269)
- Fixed `ippeveprinter` crash when there was no DNS-SD service (Issue #270)
- Fixed `httpConnectAgain` not resetting (de)compression state (Issue #274)
- Fixed `ipptransform` leaving a readable copy of the printed documents in the
  temporary directory.
- Fixed embedded GitHub OAuth metadata.
- Fixed UTF-8 safe truncation of values with `ippAdd/SetStringf[v]`.
- Fixed `ipptool` to look before the ".gz" in a filename.
- Fixed nested parentheses with `ippfind`.
- Fixed saving of public certificates when no private key is available.
- Fixed raster validation code to handle packed 3-color data properly.


v3.0.5 - 2026-11-27
-------------------

- SECURITY-4.3: The IPP parser workaround for broken out-of-band values could
  yield NULL string pointers that later caused a crash (GHSA-x75c-fjjg-wmmp)
- Updated the HTTP parser to strip trailing whitespace in header values, reject
  unknown transfer encodings (Issue #208)
- Updated the HTTP parser to skip trailer headers and chunk extensions
  (Issue #211)
- Updated `cupsGetCrentialsTrust` validation of site certificates (Issue #213)
- Updated the HTTP parser to validate Content-Length values (Issue #219)
- Updated the IPP file and message parsers to use the same nesting limit
  (Issue #222)
- Fixed `ipptransform` annotation support (Issue #71)
- Fixed `httpAddrListen` error handling on Windows (Issue #210)
- Fixed an `ippfind` quoting issue on Windows (Issue #212)
- Fixed issue with subjectAltName matching with OpenSSL (Issue #214)
- Fixed management of name/textWithLanguage language identifiers (Issue #215,
  Issue #230)
- Fixed a page counting issue in `ipptransform` (Issue #216)
- Fixed error handling in `cupsJWTMakePrivateKey` and
  `cupsOAuthMakeBase64Random` when generating random data (Issue #217)
- Fixed a race condition with `cupsThreadCreate` on Windows (Issue #218)
- Fixed a DNS-SD unquoting issue when enumerating destinations (Issue #224)
- Fixed Host: validation of IP addresses in `ippeveprinter` (Issue #225)
- Fixed validation of CSRs (Issue #227)
- Fixed a potential TXT record overflow in the Windows version of
  `cupsDNSSDServiceAdd` (Issue #228)
- Fixed potential spool directory issues in `ippeveprinter` (Issue #231)
- Fixed certificate memory leak in OpenSSL code (Issue #233)
- Fixed SYSTEM crypto options for GNU TLS (Issue #234)
- Fixed an issue when deleting an attribute while iterating over the attributes
  in a message (Issue #237)
- Fixed a memory leak on HTTP connections if the content coding for the current
  request or response is interrupted.


v3.0.4 - 2026-11-05
-------------------

- SECURITY-3.5: Updated `cupsOAuthGetTokens` to do more validation of the access
  token (GHSA-mq7v-g5c2-75fg)
- SECURITY-2.3: `cupsGetDests` did not validate printer/server responses
  (GHSA-hp44-ph36-rc52)
- Added `cupsDNSSDSetHostName` function.
- Added Swedish localization (Issue #174)
- Added missing `cups_serverroot` variable to "pkg-config" file.
- Updated cookie handling to separate Cookie and Set-Cookie headers (Issue #161)
- Updated `cupsOAuthGetTokens` to support multiple audience values (Issue #166)
- Updated JSON code to support escaped Unicode surrogate pairs (Issue #169)
- Updated `httpSeparateURI` to better detect out of range port numbers
  (Issue #179)
- Updated `ippValidateAttribute` to check name and text values against RFC 5198
  (Issue #180)
- Updated `cupsSignCredentialsRequest` to validate all common names (Issue #189)
- Updated `cupsOAuthGetUserId` to properly expire stale user information
  (Issue #190)
- Updated `cupsOAuthMakeAuthorizationURL` to require the authorization endpoint
  to be a "https" URL (Issue #193)
- Updated `cupsJWTHasValidSignature` to use a constant-time comparison function
  for HMAC signatures.
- Updated `ippeveprinter` to support a single test password.
- Updated `ippeveprinter` to support OAuth/OpenID authorization.
- Updated `ippeveprinter` to add a date/time stamp when logging to a file.
- Updated dateTime parsing in IPP files.
- Updated the HTTP implementation to reduce stack usage.
- Updated `cupsGetRand` and `cupsOAuthMakeBase64Random` to use better random
  data, when available.
- Now explicitly validate IPP attribute names as keyword strings.
- Fixed `httpGetDateString` with bad date/time values (Issue #167)
- Fixed a potential buffer overflow in `cupsDNSSDAssembleFullName` on Windows
  (Issue #170)
- Fixed a potential string overrun when loading .strings files (Issue #171)
- Fixed `cupsSignCredentialsRequest` to reject requests with a bad signature
  (Issue 172)
- Fixed `httpPeek` return value with compressed message bodies (Issue #175)
- Fixed a potential integer overflow with `pwgMediaForPWG` (Issue #176)
- Fixed some character testing that wasn't safe on platforms with a signed
  `char` type (Issue #177)
- Fixed support for mDNSResponder on Windows (Issue #178)
- Fixed `cupsGetCredentialsTrust` to properly validate the signatures of
  CA-signed credentials (Issue #181)
- Fixed error checking in `cupsOAuthGetAuthorizationCode` (Issue #182)
- Fixed the handling of `ATTR-IF-[NOT-]DEFINED` in IPP files (Issue #185)
- Fixed a potential race condition in `cupsEnumDests` (Issue #186)
- Fixed a bug in `cupsJSONExportString` when exporting a child node (Issue #187)
- Fixed the ECDSA P-256 curve used for JWT and X.509 certificates and signatures
  (Issue #188)
- Fixed `ipptransform` margins for small media sizes (Issue #191)
- Fixed `ipptransform` output of more than 10000 pages (Issue #194)
- Fixed `cupsLangFind` issue with POSIX locale (Issue #196)
- Fixed custom media size buffering (Issue #198)
- Fixed a DNS-SD browsing issue on Windows (Issue #199)
- Fixed `httpGetHostname` on Windows (Issue #200)
- Fixed handling of "%c" formatting in `cupsFormatString` (Issue #201)
- Fixed DNS-SD threading issues on Windows (Issue #204)
- Fixed issues related to extension tag values (Issue #205)
- Fixed the loading of the default DigestOptions value (Issue #206)
- Fixed cancellation of the current active job in `ippeveprinter` (Issue #207)
- Fixed PAM support in `ippeveprinter`.
- Fixed a typo in the JWT HS verification code.
- Fixed `ippValidateAttribute` not returning `false` for too-long URIs.
- Fixed a memory leak in `httpGetSecurity` when using GNU TLS.
- Fixed a memory leak in `cupsJWTImportString`.
- Fixed a bug in `cupsJWTExportString` with JSON output.
- Fixed too-permissive parser in `cupsJSONImportString`.


v3.0.3 - 2026-08-20
-------------------

- CVE-2026-NNNNN: The `cupsUTF32toUTF8` function incorrectly treated UTF-32
  values as 64-bit.
- Now run `ldconfig` on Linux after installing the shared library (Issue #148)
- Now use dateTime variants of Job attributes.
- Added Chinese media sizes (Issue #152)
- Added length checks for JWT signatures (Issue #155)
- Added language code validation to nameWithLanguage and textWithLanguage
  values.
- Updated the configure script to look for PDFio v1.2 or later.
- Fixed a non-blocking IO bug that impacted GNOME.
- Fixed a potential buffer overflow in `cupsFormEncode`.
- Fixed long number string error handling in `cupsJSONImportXxx`.
- Fixed HTTP state for POST/PUT with an empty message body (Issue #149)
- Fixed the example RPM spec file (Issue #150)
- Fixed the `ipptool` "get-printer-attributes-suite.test" test file (Issue #154)
- Fixed potential buffer overflow in `cupsCopyDestConflicts`.
- Fixed potential buffer overrun in `cupsDoAuthentication` (Issue #156)
- Fixed potential buffer overrun in `cupsSignCredentialsRequest`.
- Fixed X.509 name checks using OpenSSL.
- Fixed renewal of expired self-signed certificates.
- Fixed potential buffer overflow in Windows DNS-SD code.
- Fixed potential buffer underflow in `ippAdd/SetStringf(v)`.


v3.0.2 - 2026-06-05
-------------------

- Updated `ipptool` to limit the range of supported raster resolutions for the
  generated test page content from 1 to 9600dpi.
- Fixed a recursion issue with encoding of nested collections.
- Fixed a potential margin issue when generating A4 PCL from `ipptransform`.
- Fixed exporting of JSON with very large numbers.
- Fixed page header validation in `cupsRasterReadHeader` and
  `cupsRasterWriteHeader` for banded raster data.
- Fixed potential crash bug in `cupsCheckDestSupported` function.
- Fixed a duplicate printer bug in `cupsEnumDests` and `cupsGetDests`.


v3.0.1 - 2026-04-09
-------------------

- Updated the internal implementation of `ipp_t` to avoid issues on some
  embedded platforms (Issue #141)
- Updated `httpAddrLookup` to return a numeric address when the resolver
  returns "localhost" for a non-loopback address.
- Updated `cupsFileGetConf` and `cupsFilePutConf` to escape more characters.
- Updated `cupsRasterReadHeader` to validate more of the page header values.
- Updated `ippeveprinter` to support custom "printer-state-reasons" keyword
  values (Issue #142)
- Fixed a bug when the `ippFindXxx` and `ippSetXxx` functions were mixed
  (Issue #138)
- Fixed error handling in the low-level TLS read/write functions.


v3.0.0 - 2026-01-08
-------------------

- Added `cupsLangIsRTL` API.
- Added `cupsOAuthGetDeviceGrant`, `cupsOAuthGetJWKS`, and `cupsOAuthGetUserId`
  APIs.
- Added `httpGetCookieValue` and `httpGetSecurity` APIs.
- Added an "install" sub-command to the `cups-x509` command.
- Added a "--user-agent" option to the `ipptool` command.
- Updated documentation (Issue #113)
- Updated the `cupsOAuth` APIs to support sharing of some OAuth values between
  the system (root) and per-user cache values.
- Updated the `cupsJWTNew` API to accept an optional JSON claims object.
- Updated the `httpSetCookie` API to support multiple "Set-Cookie:" header
  values.
- Updated `ippfind` to use the `cupsGetClock` API.
- Updated `ippeveprinter` to include all ready and supported attributes and
  values in the environment when processing a job.
- Fixed `ipptransform` media handling to preserve input document dimensions when
  "media" or "media-col" are not specified (Issue #102)
- Fixed `cupsJSONExport` functions with empty arrays or objects.
- Fixed `httpGetDateTime` for dates in the far future (Issue #124)
- Fixed input checks for `cupsCreateCredentials` and
  `cupsCreateCredentialsRequest` APIs (Issue #125)
- Fixed return values of `ippDateToTime` when the timezone isn't GMT.
- Fixed a potential timing issue with `cupsEnumDests`.
- Fixed a bug in the Avahi implementation of `cupsDNSSDBrowseNew`.
- Fixed a memory leak in `httpClose`.
- Fixed some Coverity-detected issues.
- Fixed support for device authorization grants.


v3.0rc4 - 2025-03-18
--------------------

- Added `cupsCopyCredentialsPublicKey` API.
- Added `cupsGetClock` API.
- Added `cupsJWTLoadCredentials` API.
- Added "client.conf" man page.
- Added `cups-oauth` and `cups-x509` utilities (Issue #108)
- Updated documentation (Issue #99)
- Updated the `ipptool` utility to support the `--bearer-token` and
  `--client-name` options.
- Updated `cupsOAuthGetMetadata` to support Microsoft Azure/Entra OAuth
  servers.
- Updated `ipptransform` to support generation of PCLm output in addition to PWG
  Raster data.
- Updated `cupsEnumDests` and `cupsGetDests` to support printer browsing and
  filtering options in client.conf (Issue #106)
- Fixed handling of finishings/finishings-col and media/media-col in the
  `ippeveprinter` tool (Issue #95)
- Fixed a duplicate printer reporting bug in `cupsGetDests`.
- Fixed handling of `NULL` path in `cupsSaveCredentials` API.
- Fixed handling of default authorization strings.
- Fixed validation of dateTime values with time zones more than UTC+11.


v3.0rc3 - 2024-10-22
--------------------

- Updated `cupsCreateCertificateRequest` to store the new private key
  separately.
- Updated `cupsSaveCredentials` to validate the input credentials, support
  using a saved private key from `cupsCreateCertificateRequest`, and support
  credential removal as documented.
- Updated the raster functions to report more issues via
  `cupsRasterGetErrorString`.
- Fixed a crash bug on Windows.


v3.0rc2 - 2024-10-15
--------------------

- Updated `httpConnectAgain` to re-validate the server's X.509 certificate
  (Issue #90)
- Updated the source tarball script to include the PDFio sources.
- Fixed handling of empty resolution values passed to `ipptool` (Issue #63)
- Fixed a compressed file error handling bug (Issue #91)
- Fixed the default User-Agent string sent in requests.
- Fixed a recursion issue in `ippReadIO`.


v3.0rc1 - 2024-09-20
--------------------

- Added `cupsFormatString` and `cupsFormatStringv` APIs to safely format UTF-8
  strings.
- Added support for per-user instances of `cups-locald` (Issue #69)
- Added `httpConnectURI` API.
- Added "end" argument to `cupsParseOptions` API.
- Renamed `httpReconnect` to `httpConnectAgain`.
- Updated `cupsDestInfo` to accept a `cups_dest_flags_t` argument.
- Updated `cupsCopyString` and `cupsConcatString` APIs to safely terminate UTF-8
  strings.
- Updated list of attributes included in the destination options.
- Updated `cupsAddIntegerOption` and `cupsGetIntegerOption` to use the `long`
  type.
- Updated `httpAddrConnect()` to handle `POLLHUP` together with `POLLIN` or
  `POLLOUT`.
- Updated the various tool man pages, usage output, and examples.
- Updated `ippCreateRequestedArray` for the Get-Documents and
  Get-Output-Device-Attributes operations.
- Updated `ipptool` to validate IPP, PDF, and .strings files using the
  "WITH-[ALL-]CONTENT" predicate (Issue #87)
- Now use installed PDFio library, if available.
- Now use NotoSansMono font for `ipptransform` text conversions.
- Brought back IPP/2.x and related conformance test files (Issue #85)
- The `ipptransform` program now supports uncollated copies.
- Fixed GNU TLS crash.
- Fixed PCL output from `ipptransform` (Issue #72)
- Fixed JSON output from `ipptool`.
- Fixed hang/crash in `cupsEnumDests`/`cupsGetDests` (Issue #74)
- Fixed encoding of IPv6 addresses in HTTP requests (Issue #78)
- Fixed encoding of `IPP_TAG_EXTENSION` values in IPP messages (Issue #80)
- Fixed error handling when reading a mixed `1setOf` attribute (Issue #83)
- Fixed non-quick copy of collection values.
- Fixed error handling in `cupsConnectDest`.
- Fixed TLS negotiation using OpenSSL with servers that require the TLS SNI
  extension.
- Fixed a certificate loading issue with OpenSSL.
- Fixed cupsAreCredentialsValidForName with OpenSSL.
- Fixed how `ippeveprinter` responds to an unsupported request character set.


v3.0b2 - 2023-10-05
-------------------

- Added the `ipptransform` command to replace/upgrade the `ippevepcl` and
  `ippeveps` commands (Issue #65)
- Added `cupsFormDecode` and `cupsFormEncode` APIs (Issue #49)
- Added `cupsJWT` APIs to support JSON Web Tokens (Issue #50, Issue #52)
- Added `ippAddCredentialsString` and `ippCopyCredentialsString` APIs
  (Issue #58)
- Added `cupsCreateCredentialsRequest` and `cupsSignCredentialsRequest` APIs and
  updated `cupsCreateCredentials` API to better support X.509 certificates
  (Issue #59)
- Updated the configure script to add `_FORTIFY_SOURCE=3` (previous level was 2)
  when not using address sanitizer and when it hasn't already been added
  (Issue #51)
- Updated the `httpAddrListen` function to use the maximum backlog value.
- Fixed ipptool limit on the size of an attribute value that would be printed
  (Issue #5)
- Fixed some configure script issues (Issue #48)
- Fixed JSON output bug in ipptool.
- Fixed `CUPS_DNSSD_IF_INDEX_LOCAL` when using Avahi.


v3.0b1 - 2023-02-09
-------------------

- Documentation updates (Issue #32)
- Split out libcups and tools from CUPS 2.x.
- Simplified the configure script.
- Now require a C99-capable C compiler.
- Now require GNU TLS, LibreSSL, or OpenSSL.
- Now require ZLIB.
- Now require POSIX or Windows threading support.
- Now require the `poll` function (`WSAPoll` on Windows).
- Now install with a prefix by default to allow coexistance with CUPS 2.x
  (Issue #21)
- Added new `GENERATE-FILE` directive for `ipptool` test files.
- Added new `ATTR-IF-DEFINED` and `ATTR-IF-NOT-DEFINED` directives to IPP data
  files (Issue #3)
- Added `ippFile` API for working with IPP data files as used by `ipptool`,
  `ippexeprinter`, and other tools (Issue #14)
- Added a roll to the default color ippeveprinter printer.
- Added new DNS-SD API (Issue #19)
- Added new PWG media sizes.
- Added new `WITH-ALL-VALUES-FROM` predicate for ipptool files (Issue #20)
- Added new `SAVE-ALL-CONTENT`, `WITH-ALL-CONTENT`, and `WITH-ALL-MIME-TYPES`
  predicates for ipptool files (Issue #22)
- Added, modernized, and promoted the localization interfaces to public API
  (Issue #24)
- Added public JSON API (Issue #31)
- Added new `basename` variable for use in ipptool files (Issue #44)
- Updated the CUPS API for consistency.
- Fixed ipptool's handling of EXPECT for member attributes (Issue #4)
- Fixed ipptool's support for octetString values (Issue #23)
- Removed all obsolete/deprecated CUPS 2.x APIs.
- Removed (obsolete) Kerberos support.
- Removed support for SecureTransport (macOS) due to deprecation of the platform
  API.
- Removed support for SChannel (Windows) due to restrictions on its use in
  domain accounts.
