classdef PFA_AUTOMOTIVE < matlab.apps.AppBase

    % Properties that correspond to app components
    properties (Access = public)
        EEINAUTOMOTIVESYSTEMStationnementUIFigure  matlab.ui.Figure
        UniteStationnementButtonGroup   matlab.ui.container.ButtonGroup
        ActivationCapteurArriereButton_2  matlab.ui.control.RadioButton
        ActivationCapteurAvantButton_2  matlab.ui.control.RadioButton
        ActivationdesdeuxCapteurButton  matlab.ui.control.RadioButton
        OffButton                       matlab.ui.control.RadioButton
        Lamp_13                         matlab.ui.control.Lamp
        Lamp_12                         matlab.ui.control.Lamp
        Image                           matlab.ui.control.Image
        CARLightningandParkingLabel     matlab.ui.control.Label
        CommandEditField                matlab.ui.control.EditField
        CommandEditFieldLabel           matlab.ui.control.Label
        ValiderButton                   matlab.ui.control.Button
        BandRateEditField               matlab.ui.control.EditField
        BandRateEditFieldLabel          matlab.ui.control.Label
        SerialPortEditField             matlab.ui.control.EditField
        SerialPortEditFieldLabel        matlab.ui.control.Label
        DisconnectButton                matlab.ui.control.Button
        ConnectButton                   matlab.ui.control.Button
        ObstaclearrieredetecteButton    matlab.ui.control.Button
        ObstacledroitdetecteButton      matlab.ui.control.Button
        Lamp_8                          matlab.ui.control.Lamp
        Lamp_10                         matlab.ui.control.Lamp
        Lamp_9                          matlab.ui.control.Lamp
        Lamp_7                          matlab.ui.control.Lamp
        UnitedeclairageButtonGroup      matlab.ui.container.ButtonGroup
        EclairageinterieurButton        matlab.ui.control.RadioButton
        FeuxdeRouteButton_2             matlab.ui.control.RadioButton
        FeuxdecroissementButton         matlab.ui.control.RadioButton
        ClignotementsgaucheButton       matlab.ui.control.RadioButton
        ClignotementsdroitButton        matlab.ui.control.RadioButton
        Off_lightingButton              matlab.ui.control.RadioButton
        Lamp_3                          matlab.ui.control.Lamp
        Lamp_6                          matlab.ui.control.Lamp
        Lamp                            matlab.ui.control.Lamp
        Lamp_2                          matlab.ui.control.Lamp
        Lamp_5                          matlab.ui.control.Lamp
        Lamp_4                          matlab.ui.control.Lamp
        CommandEditField1               matlab.ui.control.TextArea
        CommandLabel                    matlab.ui.control.Label
        ContextMenu                     matlab.ui.container.ContextMenu
        Menu                            matlab.ui.container.Menu
        Menu2                           matlab.ui.container.Menu
    end

   
          
     properties (Access = private)
    FeuxDetresseActive % État des feux de détresse

    end
     properties (Access = private)
          
          sp2
        value2
    end
    methods (Access = private)
        
    end

    % Callbacks that handle component events
    methods (Access = private)

        % Selection changed function: UnitedeclairageButtonGroup
        function UnitedeclairageButtonGroupSelectionChanged(app, event)
            selectedButton = app.UnitedeclairageButtonGroup.SelectedObject;
            if selectedButton==app.ClignotementsdroitButton
                 app.CommandEditField1.Value= '0011 0001 0001';
                    app.FeuxDetresseActive = false; % Désactiver les feux de détresse
               for i = 1:3 % Par exemple, éteindre et allumer 3 fois
                app.Lamp.Color = 'white';
              
                pause(0.5);
                app.Lamp.Color = '#ffa800'; % Couleur 
                
                pause(0.5);
               end


            elseif selectedButton==app.ClignotementsgaucheButton
                 app.CommandEditField1.Value= '0011 0001 0010';
                    app.FeuxDetresseActive = false; % Désactiver les feux de détresse
            for i = 1:3 % Par exemple, éteindre et allumer 3 fois
                app.Lamp_4.Color = 'white';
                pause(0.5);

                app.Lamp_4.Color = '#ffa800'; % Couleur 
                pause(0.5);  
           
           end
           


        elseif selectedButton==app.FeuxdecroissementButton
             app.CommandEditField1.Value= ' 0011 0001 0011';
                app.FeuxDetresseActive = false; % Désactiver les feux de détresse
              app.Lamp_2.Color = 'yellow'; % Exemple d'activation de lampe
             app.Lamp_5.Color = 'yellow'; % Exemple d'activation de lampe

        elseif selectedButton==app.FeuxdeRouteButton_2
              app.CommandEditField1.Value= ' 0011 0001 0100';
                app.FeuxDetresseActive = false; % Désactiver les feux de détresse
                app.Lamp_2.Color = 'blue'; % Exemple d'activation de lampe
             app.Lamp_5.Color = 'blue'; % Exemple d'activation de lampe
              app.Lamp_3.Color = 'blue'; % Exemple d'activation de lampe
             app.Lamp_6.Color = 'blue'; % Exemple d'activation de lampe

         elseif selectedButton==app.FeuxdedetresseButton_2
               app.CommandEditField1.Value= ' 0011 0001 0101';
              app.FeuxDetresseActive = true; % Activer les feux de détresse
        
    % Boucle principale pour le clignotement
    while app.FeuxDetresseActive 
        
        % Clignotement "allumé"
        app.Lamp.Color = 'yellow';
        app.Lamp_2.Color = 'yellow';
        app.Lamp_5.Color = 'yellow';
        app.Lamp_4.Color = 'yellow';
        app.Lamp_9.Color = 'red';
        app.Lamp_10.Color = 'red';
        app.Lamp_7.Color = 'yellow';
        app.Lamp_8.Color = 'yellow';
        pause(0.5);

        % Clignotement "éteint"
        app.Lamp.Color   = 'white';
        app.Lamp_2.Color = 'white';
        app.Lamp_5.Color = 'white';
        app.Lamp_4.Color = 'white';
        app.Lamp_9.Color = 'white';
        app.Lamp_10.Color = 'white';
        app.Lamp_7.Color = 'white';
        app.Lamp_8.Color = 'white';
        pause(0.5);
    end

    
        elseif selectedButton==app.EclairageinterieurButton
            app.CommandEditField1.Value=' 0011 0001 0110';

       

            elseif selectedButton==app.Off_lightingButton
        app.CommandEditField1.Value= '0011 0001 0000';
        app.FeuxDetresseActive = false; % Désactiver les feux de détresse
        app.Lamp.Color   = 'yellow';
        app.Lamp_2.Color = 'white';
        app.Lamp_5.Color = 'white';
        app.Lamp_4.Color = 'yellow';
        app.Lamp_9.Color = 'red';
        app.Lamp_10.Color = 'red';
        app.Lamp_7.Color = 'white';
        app.Lamp_8.Color = 'white'; 
        app.Lamp_3.Color = 'white'; 
        app.Lamp_6.Color = 'white'; 
            
             

            end
         
        end

        % Callback function
        function OFF_GPSButtonPushed(app, event)
             app.CommandEditField1.Value= '0011 0010 0000';
        end

        % Callback function
        function LocalisationGPSButtonPushed(app, event)
             app.CommandEditField1.Value= '0011 0010 0001';
        end

        % Callback function
        function NavigationroutiereButtonPushed(app, event)
            app.CommandEditField1.Value= '0011 0010 0010';
        end

        % Callback function
        function OFF_RaddarButtonPushed(app, event)
             app.CommandEditField1.Value= '0011 0011 0000';
        end

        % Button pushed function: ObstacledroitdetecteButton
        function ObstacledroitdetecteButtonPushed(app, event)
             app.CommandEditField1.Value= '0011 0011 0001';
        end

        % Callback function
        function ObstacleavantdetecteButtonPushed(app, event)
             app.CommandEditField1.Value= '0011 0011 0010';
        end

        % Button pushed function: ObstaclearrieredetecteButton
        function ObstaclearrieredetecteButtonPushed(app, event)
             app.CommandEditField1.Value= '0011 0011 0011';
        end

        % Callback function
        function ObstaclegauchedetecteButtonPushed(app, event)
             app.CommandEditField1.Value= '0011 0011 0100';
        end

        % Button pushed function: ConnectButton
        function ConnectButtonPushed(app, event)
              portName=app.SerialPortEditField.Value
            BR=app.BandRateEditField.Value
            app.CommandEditField.Value=portName+" "+ BR
           %app.sp2=serialport("COM4",9600)
           portName="COM"+portName
           app.sp2=serialport(portName,str2num(BR))
          % writeline(app.sp2," ")
          % pause(5)
          % writeline(app.sp2,"1")
        end

        % Button pushed function: DisconnectButton
        function DisconnectButtonPushed(app, event)
             delete(app.sp2)
        end

        % Button pushed function: ValiderButton
        function ValiderButtonPushed(app, event)
                   comm1=app.CommandEditField.Value
            writeline(app.sp2,comm1)
        end
    end

    % Component initialization
    methods (Access = private)

        % Create UIFigure and components
        function createComponents(app)

            % Get the file path for locating images
            pathToMLAPP = fileparts(mfilename('fullpath'));

            % Create EEINAUTOMOTIVESYSTEMStationnementUIFigure and hide until all components are created
            app.EEINAUTOMOTIVESYSTEMStationnementUIFigure = uifigure('Visible', 'off');
            app.EEINAUTOMOTIVESYSTEMStationnementUIFigure.Color = [0.651 0.651 0.651];
            app.EEINAUTOMOTIVESYSTEMStationnementUIFigure.Position = [100 100 1050 629];
            app.EEINAUTOMOTIVESYSTEMStationnementUIFigure.Name = 'EEIN >> AUTOMOTIVE SYSTEM >>Stationnement';

            % Create CommandLabel
            app.CommandLabel = uilabel(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.CommandLabel.HorizontalAlignment = 'right';
            app.CommandLabel.Position = [18 345 99 22];
            app.CommandLabel.Text = 'CAN_Commande';

            % Create CommandEditField1
            app.CommandEditField1 = uitextarea(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.CommandEditField1.Position = [132 340 234 31];

            % Create Lamp_4
            app.Lamp_4 = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp_4.Position = [650 434 20 20];
            app.Lamp_4.Color = [1 0.8588 0.2314];

            % Create Lamp_5
            app.Lamp_5 = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp_5.Position = [678 430 29 29];
            app.Lamp_5.Color = [1 1 1];

            % Create Lamp_2
            app.Lamp_2 = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp_2.Position = [872 430 29 29];
            app.Lamp_2.Color = [1 1 1];

            % Create Lamp
            app.Lamp = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp.Position = [908 439 20 20];
            app.Lamp.Color = [1 0.8588 0.2314];

            % Create Lamp_6
            app.Lamp_6 = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp_6.Position = [650 402 29 29];
            app.Lamp_6.Color = [1 1 1];

            % Create Lamp_3
            app.Lamp_3 = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp_3.Position = [908 402 29 29];
            app.Lamp_3.Color = [1 1 1];

            % Create UnitedeclairageButtonGroup
            app.UnitedeclairageButtonGroup = uibuttongroup(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.UnitedeclairageButtonGroup.SelectionChangedFcn = createCallbackFcn(app, @UnitedeclairageButtonGroupSelectionChanged, true);
            app.UnitedeclairageButtonGroup.Title = '            Unite d''eclairage';
            app.UnitedeclairageButtonGroup.Position = [94 45 228 183];

            % Create Off_lightingButton
            app.Off_lightingButton = uiradiobutton(app.UnitedeclairageButtonGroup);
            app.Off_lightingButton.Text = 'Off_lighting';
            app.Off_lightingButton.Position = [7 125 82 22];
            app.Off_lightingButton.Value = true;

            % Create ClignotementsdroitButton
            app.ClignotementsdroitButton = uiradiobutton(app.UnitedeclairageButtonGroup);
            app.ClignotementsdroitButton.Text = 'Clignotements droit ';
            app.ClignotementsdroitButton.Position = [7 102 129 22];

            % Create ClignotementsgaucheButton
            app.ClignotementsgaucheButton = uiradiobutton(app.UnitedeclairageButtonGroup);
            app.ClignotementsgaucheButton.Text = 'Clignotements gauche';
            app.ClignotementsgaucheButton.Position = [7 80 141 22];

            % Create FeuxdecroissementButton
            app.FeuxdecroissementButton = uiradiobutton(app.UnitedeclairageButtonGroup);
            app.FeuxdecroissementButton.Text = 'Feux de croissement';
            app.FeuxdecroissementButton.Position = [7 58 133 22];

            % Create FeuxdeRouteButton_2
            app.FeuxdeRouteButton_2 = uiradiobutton(app.UnitedeclairageButtonGroup);
            app.FeuxdeRouteButton_2.Text = 'Feux de Route';
            app.FeuxdeRouteButton_2.Position = [7 37 101 22];

            % Create EclairageinterieurButton
            app.EclairageinterieurButton = uiradiobutton(app.UnitedeclairageButtonGroup);
            app.EclairageinterieurButton.Text = 'Eclairage interieur';
            app.EclairageinterieurButton.Position = [7 16 119 22];

            % Create Lamp_7
            app.Lamp_7 = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp_7.Position = [650 178 29 29];
            app.Lamp_7.Color = [1 1 1];

            % Create Lamp_9
            app.Lamp_9 = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp_9.Position = [685 183 22 22];
            app.Lamp_9.Color = [0.9294 0.6392 0.6392];

            % Create Lamp_10
            app.Lamp_10 = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp_10.Position = [878 182 22 22];
            app.Lamp_10.Color = [0.9294 0.6392 0.6392];

            % Create Lamp_8
            app.Lamp_8 = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp_8.Position = [908 178 29 29];
            app.Lamp_8.Color = [1 1 1];

            % Create ObstacledroitdetecteButton
            app.ObstacledroitdetecteButton = uibutton(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure, 'push');
            app.ObstacledroitdetecteButton.ButtonPushedFcn = createCallbackFcn(app, @ObstacledroitdetecteButtonPushed, true);
            app.ObstacledroitdetecteButton.FontSize = 10;
            app.ObstacledroitdetecteButton.Position = [740 462 112 22];
            app.ObstacledroitdetecteButton.Text = 'Obstacle droit detecte';

            % Create ObstaclearrieredetecteButton
            app.ObstaclearrieredetecteButton = uibutton(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure, 'push');
            app.ObstaclearrieredetecteButton.ButtonPushedFcn = createCallbackFcn(app, @ObstaclearrieredetecteButtonPushed, true);
            app.ObstaclearrieredetecteButton.FontSize = 10;
            app.ObstaclearrieredetecteButton.Position = [736 141 122 22];
            app.ObstaclearrieredetecteButton.Text = 'Obstacle arriere detecte';

            % Create ConnectButton
            app.ConnectButton = uibutton(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure, 'push');
            app.ConnectButton.ButtonPushedFcn = createCallbackFcn(app, @ConnectButtonPushed, true);
            app.ConnectButton.Position = [22 273 100 23];
            app.ConnectButton.Text = 'Connect';

            % Create DisconnectButton
            app.DisconnectButton = uibutton(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure, 'push');
            app.DisconnectButton.ButtonPushedFcn = createCallbackFcn(app, @DisconnectButtonPushed, true);
            app.DisconnectButton.Position = [143 273 100 23];
            app.DisconnectButton.Text = 'Disconnect';

            % Create SerialPortEditFieldLabel
            app.SerialPortEditFieldLabel = uilabel(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.SerialPortEditFieldLabel.HorizontalAlignment = 'right';
            app.SerialPortEditFieldLabel.Position = [18 506 61 22];
            app.SerialPortEditFieldLabel.Text = 'Serial Port';

            % Create SerialPortEditField
            app.SerialPortEditField = uieditfield(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure, 'text');
            app.SerialPortEditField.Position = [94 506 272 22];
            app.SerialPortEditField.Value = '7';

            % Create BandRateEditFieldLabel
            app.BandRateEditFieldLabel = uilabel(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.BandRateEditFieldLabel.HorizontalAlignment = 'right';
            app.BandRateEditFieldLabel.Position = [17 455 62 22];
            app.BandRateEditFieldLabel.Text = 'Band Rate';

            % Create BandRateEditField
            app.BandRateEditField = uieditfield(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure, 'text');
            app.BandRateEditField.Position = [94 455 272 22];
            app.BandRateEditField.Value = '9600';

            % Create ValiderButton
            app.ValiderButton = uibutton(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure, 'push');
            app.ValiderButton.ButtonPushedFcn = createCallbackFcn(app, @ValiderButtonPushed, true);
            app.ValiderButton.Position = [264 265 102 38];
            app.ValiderButton.Text = 'Valider';

            % Create CommandEditFieldLabel
            app.CommandEditFieldLabel = uilabel(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.CommandEditFieldLabel.HorizontalAlignment = 'right';
            app.CommandEditFieldLabel.Position = [17 402 60 22];
            app.CommandEditFieldLabel.Text = 'Command';

            % Create CommandEditField
            app.CommandEditField = uieditfield(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure, 'text');
            app.CommandEditField.Position = [92 402 274 22];

            % Create CARLightningandParkingLabel
            app.CARLightningandParkingLabel = uilabel(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.CARLightningandParkingLabel.BackgroundColor = [0 0.4471 0.7412];
            app.CARLightningandParkingLabel.FontSize = 24;
            app.CARLightningandParkingLabel.FontWeight = 'bold';
            app.CARLightningandParkingLabel.Position = [1 579 1050 51];
            app.CARLightningandParkingLabel.Text = '                                                  CAR Lightning and Parking';

            % Create Image
            app.Image = uiimage(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Image.Position = [669 214 255 204];
            app.Image.ImageSource = fullfile(pathToMLAPP, 'car (1).png');

            % Create Lamp_12
            app.Lamp_12 = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp_12.Position = [786 417 22 22];
            app.Lamp_12.Color = [1 0 0];

            % Create Lamp_13
            app.Lamp_13 = uilamp(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.Lamp_13.Position = [786 193 22 22];
            app.Lamp_13.Color = [1 0 0];

            % Create UniteStationnementButtonGroup
            app.UniteStationnementButtonGroup = uibuttongroup(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);
            app.UniteStationnementButtonGroup.Title = '            Unite Stationnement';
            app.UniteStationnementButtonGroup.Position = [365 61 228 146];

            % Create OffButton
            app.OffButton = uiradiobutton(app.UniteStationnementButtonGroup);
            app.OffButton.Text = 'Off';
            app.OffButton.Position = [7 88 38 22];
            app.OffButton.Value = true;

            % Create ActivationdesdeuxCapteurButton
            app.ActivationdesdeuxCapteurButton = uiradiobutton(app.UniteStationnementButtonGroup);
            app.ActivationdesdeuxCapteurButton.Text = 'Activation des deux Capteur';
            app.ActivationdesdeuxCapteurButton.Position = [7 65 172 22];

            % Create ActivationCapteurAvantButton_2
            app.ActivationCapteurAvantButton_2 = uiradiobutton(app.UniteStationnementButtonGroup);
            app.ActivationCapteurAvantButton_2.Text = 'Activation Capteur Avant';
            app.ActivationCapteurAvantButton_2.Position = [7 43 153 22];

            % Create ActivationCapteurArriereButton_2
            app.ActivationCapteurArriereButton_2 = uiradiobutton(app.UniteStationnementButtonGroup);
            app.ActivationCapteurArriereButton_2.Text = 'Activation Capteur Arriere';
            app.ActivationCapteurArriereButton_2.Position = [7 21 159 22];

            % Create ContextMenu
            app.ContextMenu = uicontextmenu(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure);

            % Create Menu
            app.Menu = uimenu(app.ContextMenu);
            app.Menu.Text = 'Menu';

            % Create Menu2
            app.Menu2 = uimenu(app.ContextMenu);
            app.Menu2.Text = 'Menu2';

            % Show the figure after all components are created
            app.EEINAUTOMOTIVESYSTEMStationnementUIFigure.Visible = 'on';
        end
    end

    % App creation and deletion
    methods (Access = public)

        % Construct app
        function app = PFA_AUTOMOTIVE

            % Create UIFigure and components
            createComponents(app)

            % Register the app with App Designer
            registerApp(app, app.EEINAUTOMOTIVESYSTEMStationnementUIFigure)

            if nargout == 0
                clear app
            end
        end

        % Code that executes before app deletion
        function delete(app)

            % Delete UIFigure when app is deleted
            delete(app.EEINAUTOMOTIVESYSTEMStationnementUIFigure)
        end
    end
end