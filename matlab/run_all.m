%RUN_ALL Capsulecraft Fusion MATLAB entry point (SIMULATED).
%   Run in MATLAB desktop or MATLAB Online (MathWorks account):
%       cd matlab; run_all
%   Produces intrinsic-regulators.png, oss-node-spine.png and
%   capsulecraft-source-tones.wav beside these scripts.
%   Black Tower model: ../signal-server-engine/matlab/black_tower_model.m
clear; clc;
results = intrinsic_regulators_model(440, 98.6);
oss = oss_node_spine_model();
disp(results);
disp(oss);
fprintf('Done. SIMULATED only; external_actions_enabled=false.\n');
