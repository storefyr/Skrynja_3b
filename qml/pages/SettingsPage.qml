import QtQuick 2.6
import Sailfish.Silica 1.0

Page {
    id: settingsPage
    allowedOrientations: Orientation.Portrait

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: settingsColumn.height

        Column {
            id: settingsColumn
            width: parent.width
            spacing: Theme.paddingLarge

            PageHeader {
                title: "Indstillinger"
            }

            TextField {
                id: agentCommandField
                width: parent.width - 2 * Theme.horizontalPageMargin
                anchors.horizontalCenter: parent.horizontalCenter
                label: "Agentkommando"
                placeholderText: "f.eks. vibe-agent eller /usr/bin/vibe"
                text: "vibe-agent"
                description: "Kommandoen der starter ACP-agentprocessen lokalt"
            }

            TextField {
                id: workspaceField
                width: parent.width - 2 * Theme.horizontalPageMargin
                anchors.horizontalCenter: parent.horizontalCenter
                label: "Arbejdsmappe"
                placeholderText: "/home/nemo"
                text: "/home/nemo"
                description: "Standardmappe til filoperationer via agenten"
            }

            Button {
                anchors.horizontalCenter: parent.horizontalCenter
                text: acpClient && acpClient.connected ? "Afbryd forbindelse" : "Forbind til Vibe Code"
                color: acpClient && acpClient.connected ? Theme.errorColor : Theme.highlightColor
                onClicked: {
                    if (acpClient && acpClient.connected) {
                        acpClient.disconnectFromAgent()
                    } else {
                        var context = {
                            "workspace": workspaceField.text,
                            "agentCommand": agentCommandField.text
                        }
                        acpClient.connectToAgent(agentCommandField.text)
                    }
                }
            }

            Label {
                anchors.horizontalCenter: parent.horizontalCenter
                visible: acpClient && acpClient.lastError !== ""
                text: acpClient ? acpClient.lastError : ""
                color: Theme.errorColor
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.Wrap
                width: parent.width - 2 * Theme.horizontalPageMargin
                horizontalAlignment: Text.AlignHCenter
            }

            Label {
                anchors.horizontalCenter: parent.horizontalCenter
                visible: acpClient && acpClient.connected
                text: "Forbundet til Vibe Code via ACP"
                color: Theme.highlightColor
                font.pixelSize: Theme.fontSizeMedium
            }

            SectionHeader {
                text: "Om ACP"
            }

            Label {
                width: parent.width - 2 * Theme.horizontalPageMargin
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Agent Client Protocol (ACP) muliggør kommunikation mellem denne app og Vibe Code-agenten. Protokollen bruger JSON-RPC 2.0 over proces-stdio."
                color: Theme.secondaryColor
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.Wrap
            }
        }

        VerticalScrollDecorator {}
    }
}
