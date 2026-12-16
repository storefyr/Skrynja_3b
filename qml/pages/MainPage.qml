import QtQuick 2.6
import Sailfish.Silica 1.0

Page {
    id: mainPage
    allowedOrientations: Orientation.Portrait

    property string accumulatedResponse: ""
    property bool isStreaming: false

    SilicaFlickable {
        id: flickable
        anchors.fill: parent
        contentHeight: chatColumn.height + inputArea.height
        clip: true

        PullDownMenu {
            MenuItem {
                text: "Indstillinger"
                onClicked: pageStack.push(Qt.resolvedUrl("SettingsPage.qml"))
            }
            MenuItem {
                text: acpClient && acpClient.connected ? "Afbryd forbindelse" : "Forbind til Vibe"
                onClicked: {
                    if (acpClient && acpClient.connected) {
                        acpClient.disconnectFromAgent()
                    } else {
                        pageStack.push(Qt.resolvedUrl("SettingsPage.qml"))
                    }
                }
            }
        }

        Column {
            id: chatColumn
            width: parent.width
            spacing: Theme.paddingMedium
            topPadding: Theme.paddingLarge

            Label {
                anchors.horizontalCenter: parent.horizontalCenter
                visible: !acpClient || !acpClient.connected
                text: "Ikke forbundet til Vibe Code.\nTræk ned for at forbinde."
                color: Theme.secondaryColor
                font.pixelSize: Theme.fontSizeMedium
                horizontalAlignment: Text.AlignHCenter
            }

            Repeater {
                id: messageRepeater
                model: ListModel { id: messageModel }

                delegate: Column {
                    width: parent.width - 2 * Theme.horizontalPageMargin
                    anchors.horizontalCenter: parent.horizontalCenter
                    spacing: Theme.paddingSmall

                    Rectangle {
                        width: parent.width
                        height: Math.max(userLabel.height + Theme.paddingMedium, agentLabel.height + Theme.paddingMedium)
                        color: model.isUser ? Theme.highlightColor : Theme.primaryColor
                        opacity: 0.15
                        radius: Theme.paddingSmall
                    }

                    Label {
                        id: userLabel
                        width: parent.width
                        visible: model.isUser
                        text: model.text
                        color: Theme.primaryColor
                        font.pixelSize: Theme.fontSizeSmall
                        wrapMode: Text.Wrap
                        horizontalAlignment: Text.AlignRight
                    }

                    Label {
                        id: agentLabel
                        width: parent.width
                        visible: !model.isUser
                        text: model.text
                        color: Theme.primaryColor
                        font.pixelSize: Theme.fontSizeSmall
                        wrapMode: Text.Wrap
                    }
                }
            }

            Label {
                id: statusLabel
                anchors.horizontalCenter: parent.horizontalCenter
                visible: isStreaming || (acpClient && acpClient.lastError !== "")
                text: isStreaming ? "Vibe skriver..." : (acpClient ? acpClient.lastError : "")
                color: isStreaming ? Theme.highlightColor : Theme.errorColor
                font.pixelSize: Theme.fontSizeSmall
            }
        }

        VerticalScrollDecorator {}
    }

    Column {
        id: inputArea
        anchors {
            left: parent.left
            right: parent.right
            bottom: parent.bottom
        }
        spacing: 0

        TextField {
            id: promptField
            width: parent.width
            placeholderText: "Skriv en impuls til Vibe Code..."
            label: "Impuls"
            enabled: acpClient && acpClient.connected
            EnterKey.onClicked: sendPrompt()
        }

        Button {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Send"
            enabled: promptField.text.length > 0 && acpClient && acpClient.connected && !isStreaming
            onClicked: sendPrompt()
        }
    }

    function sendPrompt() {
        if (!acpClient || !acpClient.connected || promptField.text.length === 0) return

        messageModel.append({ text: promptField.text, isUser: true })
        acpClient.sendPrompt(promptField.text)
        accumulatedResponse = ""
        isStreaming = true
        promptField.text = ""
        flickable.scrollToBottom()
    }

    Connections {
        target: acpClient

        onStreamChunkReceived: {
            accumulatedResponse += chunk
            if (messageModel.count > 0) {
                var lastIndex = messageModel.count - 1
                var lastIsAgent = !messageModel.get(lastIndex).isUser
                if (lastIsAgent) {
                    messageModel.setProperty(lastIndex, "text", accumulatedResponse)
                } else {
                    messageModel.append({ text: accumulatedResponse, isUser: false })
                }
            } else {
                messageModel.append({ text: accumulatedResponse, isUser: false })
            }
            flickable.scrollToBottom()
        }

        onPromptResponseReceived: {
            accumulatedResponse = text
            if (messageModel.count > 0) {
                var lastIndex = messageModel.count - 1
                messageModel.setProperty(lastIndex, "text", text)
            } else {
                messageModel.append({ text: text, isUser: false })
            }
            isStreaming = false
            flickable.scrollToBottom()
        }

        onAgentThinking: {
            statusLabel.text = status
        }

        onToolCallReceived: {
            messageModel.append({ text: "🔧 " + toolName, isUser: false })
            flickable.scrollToBottom()
        }
    }
}
