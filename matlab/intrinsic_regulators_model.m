function results = intrinsic_regulators_model(freqHz, tempF)
%INTRINSIC_REGULATORS_MODEL Essential mapping model (SIMULATED).
%   Cube solar/zenith grid radius sweep with sensor shadowing,
%   electron-volt / calorie (thermo) conversion, 98.6 F node-lock,
%   dielectric reference table, and source-byte tone/WAV rendering.
%   No RF is emitted; frequency is a model input only.
%   Erik Ivan Rivera, DBA D3M13N CAPSULECRAFT. external_actions_enabled=false.
    if nargin < 1, freqHz = 440; end
    if nargin < 2, tempF = 98.6; end

    zenithHeightM = 1.778;          % standing zenith-axis (+Z) height
    nodeLockF = 98.6; nodeLockC = 37.0;
    eVJoules = 1.602176634e-19; calorieJoules = 4.184;
    planckEvS = 4.135667696e-15;

    photonEv = planckEvS * freqHz;
    photonJ = photonEv * eVJoules;
    tempC = (tempF - 32) * 5 / 9;
    locked = abs(tempF - nodeLockF) <= 0.5;

    % Dielectric reference permittivities (textbook, room temperature).
    dielectrics = struct( ...
        'name', {'vacuum','dry air','glass','water'}, ...
        'relativePermittivity', {1.0, 1.0006, 6.0, 80.0});

    % Receptive sensors in the cube (x, y, z metres), REG-AGENT-01.
    sensors = struct( ...
        'id', {'SENSOR-ZENITH','SENSOR-SOLAR','SENSOR-CAPSULE', ...
               'SENSOR-DIELECTRIC','SENSOR-RADIOGRAPH','SENSOR-TELEMETRY'}, ...
        'pos', {[0 0 zenithHeightM], [1 0 0.889], [0.4 0.4 0.889], ...
                [-0.8 0.3 0.5], [0.2 -0.9 1.2], [-0.5 -0.5 0.2]});

    % 12-step auto-synchronize radius sweep + shadowing.
    seen = {};
    for step = 0:11
        angle = step * 30;
        hits = sweepStep(sensors, angle, 2.0);
        for h = 1:numel(hits), seen{end+1} = hits(h).id; end %#ok<AGROW>
    end
    seen = unique(seen);

    % Source-byte binary conversion -> tones -> WAV (speaker-ready).
    source = 'ZENITH-01 SOLAR-02 capsule organism-bot registry REG-AGENT-01';
    bytes = uint8(source);
    tonesHz = 220 * 2 .^ (double(bytes) / 255);
    sampleRate = 22050; perTone = round(sampleRate * 0.09);
    audio = zeros(1, perTone * numel(tonesHz));
    for k = 1:numel(tonesHz)
        t = (0:perTone-1) / sampleRate;
        env = 1 - (0:perTone-1) / perTone * 0.6;
        audio((k-1)*perTone+1:k*perTone) = ...
            0.35 * env .* sin(2 * pi * tonesHz(k) * t);
    end
    wavFile = fullfile(fileparts(mfilename('fullpath')), ...
                       'capsulecraft-source-tones.wav');
    audiowrite(wavFile, audio, sampleRate);

    % Cube / zenith grid figure.
    fig = figure('Name', 'Capsulecraft Fusion - Intrinsic Regulators', ...
                 'Color', 'k');
    hold on; grid on; axis equal;
    plot3([0 0], [0 0], [0 zenithHeightM], 'y-', 'LineWidth', 3);
    for i = 1:numel(sensors)
        p = sensors(i).pos;
        plot3(p(1), p(2), p(3), 'go', 'MarkerFaceColor', 'g');
        text(p(1), p(2), p(3), [' ' sensors(i).id], 'Color', 'w');
    end
    xlabel('x (m)'); ylabel('y (m)'); zlabel('zenith +Z (m)');
    title(sprintf('SIMULATED - %g Hz - %.4g eV - node-lock %s', ...
                  freqHz, photonEv, string(locked)), 'Color', 'y');
    pngFile = fullfile(fileparts(mfilename('fullpath')), ...
                       'intrinsic-regulators.png');
    saveas(fig, pngFile);

    results = struct('simulated', true, 'externalActionsEnabled', false, ...
        'registryAgent', 'REG-AGENT-01', 'freqHz', freqHz, ...
        'periodNs', 1e9 / freqHz, 'photonEv', photonEv, ...
        'photonJoules', photonJ, 'photonCalories', photonJ / calorieJoules, ...
        'tempF', tempF, 'tempC', tempC, 'nodeLockF', nodeLockF, ...
        'nodeLockC', nodeLockC, 'locked', locked, ...
        'dielectrics', dielectrics, 'sensorsSeen', {seen}, ...
        'tonesHz', tonesHz, 'wavFile', wavFile, 'pngFile', pngFile);
    fprintf(['SIMULATED intrinsic regulators: %g Hz, %.4g eV, ' ...
             'node-lock %s, %d sensors seen\n'], ...
            freqHz, photonEv, string(locked), numel(seen));
end

function hits = sweepStep(sensors, angleDeg, radiusM)
    hits = struct('id', {}, 'distanceM', {}, 'bearingDeg', {}, ...
                  'shadowed', {});
    for i = 1:numel(sensors)
        p = sensors(i).pos;
        d = hypot(p(1), p(2));
        bearing = mod(atan2d(p(2), p(1)), 360);
        delta = abs(mod(bearing - angleDeg + 180, 360) - 180);
        if d <= radiusM && (d < 0.05 || delta <= 12)
            hits(end+1) = struct('id', sensors(i).id, 'distanceM', d, ...
                'bearingDeg', bearing, 'shadowed', false); %#ok<AGROW>
        end
    end
    if isempty(hits), return; end
    [~, order] = sort([hits.distanceM]);
    hits = hits(order);
    for i = 2:numel(hits)
        for j = 1:i-1
            if abs(hits(j).bearingDeg - hits(i).bearingDeg) <= 6
                hits(i).shadowed = true;
            end
        end
    end
end
