-- Capsulecraft trigger empowerment (Erik runs this in phpMyAdmin).
-- Empowers verified triggers false -> true in a dedicated registry
-- table. Idempotent: safe to run more than once. No credentials,
-- no raw MAC addresses, no external actions are enabled by this file:
-- external_actions_enabled and rf_emission stay FALSE by design.

CREATE TABLE IF NOT EXISTS capsulecraft_trigger_registry (
  trigger_name VARCHAR(128) NOT NULL PRIMARY KEY,
  enabled TINYINT(1) NOT NULL DEFAULT 0,
  state VARCHAR(16) NOT NULL DEFAULT 'UNKNOWN',
  evidence VARCHAR(512) NOT NULL DEFAULT '',
  updated_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
    ON UPDATE CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT INTO capsulecraft_trigger_registry
  (trigger_name, enabled, state, evidence) VALUES
  ('database_schema_present', 1, 'VERIFIED',
   'phpMyAdmin listing 2026-12-17: 49 tables, 154 rows'),
  ('airlink_tables_seeded', 1, 'VERIFIED',
   'airlink_daemons 4, nodes 5, identifiers 13, endpoints 8'),
  ('ble_scan_observed', 1, 'OBSERVED',
   'scan 2026-12-17 01:58:44, 43 devices, 100 advertisements'),
  ('cubicle_matrix_simulated', 1, 'SIMULATED',
   'Cubicle Matrix HD Three.js simulation telemetry'),
  ('left_shoulder_loop', 1, 'SIMULATED',
   'loop-automated map-router model, STOP revokes'),
  ('oss_essentials', 1, 'SIMULATED',
   'AIRLINK v2.9.0 oss essentials + fusion console'),
  ('external_actions_enabled', 0, 'VERIFIED',
   'held false by design: no RF/OTA, no calls, consent gates stay'),
  ('rf_emission', 0, 'VERIFIED',
   'model inputs only, nothing transmitted'),
  ('device_identity_verified', 0, 'UNKNOWN',
   'BLE labels do not establish ownership or purpose')
ON DUPLICATE KEY UPDATE
  enabled = VALUES(enabled),
  state = VALUES(state),
  evidence = VALUES(evidence);

SELECT trigger_name, enabled, state, evidence
FROM capsulecraft_trigger_registry
ORDER BY trigger_name;
